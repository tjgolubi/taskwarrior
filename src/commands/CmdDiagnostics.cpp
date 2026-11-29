////////////////////////////////////////////////////////////////////////////////
//
// Copyright 2006 - 2021, Tomas Babej, Paul Beckingham, Federico Hernandez.
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included
// in all copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS
// OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL
// THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.
//
// https://www.opensource.org/licenses/mit-license.php
//
////////////////////////////////////////////////////////////////////////////////

#include <cmake.h>
// cmake.h include header must come first

#include <Color.h>

#include <CmdDiagnostics.h>
#include <Context.h>
#include <RX.h>
#include <format.h>
#include <shared.h>
#include <stdlib.h>
#include <time.h>

#include <tjg/color.hpp>

#include <algorithm>
#include <iomanip>
#include <print>
#include <sstream>
#include <utility>
#ifdef HAVE_COMMIT
#include <commit.h>
#endif

namespace clr = tjg::color;

////////////////////////////////////////////////////////////////////////////////
CmdDiagnostics::CmdDiagnostics() {
  _keyword = "diagnostics";
  _usage = "task          diagnostics";
  _description = "Platform, build and environment details";
  _read_only = true;
  _displays_id = false;
  _needs_gc = false;
  _needs_recur_update = false;
  _uses_context = false;
  _accepts_filter = false;
  _accepts_modifications = false;
  _accepts_miscellaneous = false;
  _category = Command::Category::misc;
}

////////////////////////////////////////////////////////////////////////////////
// This command will generate output that is intended to help diagnose problems.
//
// Although this will change over time, initially this command will answer the
// kind of questions we always have to ask whenever something is wrong.
int CmdDiagnostics::execute(not_null<styled_text*> output) {
  auto bold = clr::bold(Context::getContext().color());

  styled_text report;
  std::stringstream out;
  const auto heading = [&](const char* text) {
    report += out.str();
    out.str(std::string{});
    report += styled_text{text, bold};
    clr::println(out, "");
  };

  clr::println(out, "");
  heading(PACKAGE_STRING);

  clr::println(out, "   Platform: {}\n", osName());

  // Compiler.
  heading("Compiler");
#ifdef __VERSION__
  clr::println(out, "    Version: {}", __VERSION__);
#endif
  clr::print(out, "       Caps:");
#ifdef __STDC__
  clr::print(out, " +stdc");
#endif
#ifdef __STDC_HOSTED__
  clr::print(out, " +stdc_hosted");
#endif
#ifdef __STDC_VERSION__
  clr::print(out, " +{}", __STDC_VERSION__);
#endif
#ifdef _POSIX_VERSION
  clr::print(out, " +{}", _POSIX_VERSION);
#endif
#ifdef _POSIX2_C_VERSION
  clr::print(out, " +{}", _POSIX2_C_VERSION);
#endif
#ifdef _ILP32
  clr::print(out, " +ILP32");
#endif
#ifdef _LP64
  clr::print(out, " +LP64");
#endif
  clr::println(out, " +c{} +i{} +l{} +vp{} +time_t{}", 8 * sizeof(char), 8 * sizeof(int),
               8 * sizeof(long), 8 * sizeof(void*), 8 * sizeof(time_t));

  // Compiler compliance level.
  clr::println(out, " Compliance: {}\n", cppCompliance());

  heading("Build Features");
#ifdef HAVE_COMMIT
  clr::println(out, "     Commit: {}", COMMIT);
#endif
  clr::println(out, "      CMake: {}", CMAKE_VERSION);

#ifdef HAVE_UUID_UNPARSE_LOWER
  clr::println(out, "    libuuid: libuuid + uuid_unparse_lower");
#else
  clr::println(out, "    libuuid: libuuid, no uuid_unparse_lower");
#endif

#ifdef CMAKE_BUILD_TYPE
  clr::println(out, " Build type: {}\n", CMAKE_BUILD_TYPE);
#else
  clr::println(out, " Build type: -\n");
#endif

  // Config: .taskrc found, readable, writable
  File rcFile(Context::getContext().config.file());
  heading("Configuration");
  clr::println(out, "       File: {} {}, {} bytes, mode {:o}", rcFile._data,
               (rcFile.exists() ? "(found)" : "(missing)"), rcFile.size(), rcFile.mode());

  // Config: data.location found, readable, writable
  File location(Context::getContext().config.get("data.location"));
  clr::println(out, "       Data: {} {}, {}, mode {:o}", location._data,
               (location.exists() ? "(found)" : "(missing)"),
               (location.is_directory() ? "dir" : "?"), location.mode());

  char* env = getenv("TASKRC");
  if (env) clr::println(out, "     TASKRC: {}", env);

  env = getenv("TASKDATA");
  if (env) clr::println(out, "   TASKDATA: {}", env);

  clr::println(out, "         GC: {}",
               (Context::getContext().config.getBoolean("gc") ? "Enabled" : "Disabled"));

  // Determine rc.editor/$EDITOR/$VISUAL.
  char* peditor;
  if (Context::getContext().config.get("editor") != "")
    clr::println(out, "  rc.editor: {}", Context::getContext().config.get("editor"));
  else if ((peditor = getenv("VISUAL")) != nullptr)
    clr::println(out, "    $VISUAL: {}", peditor);
  else if ((peditor = getenv("EDITOR")) != nullptr)
    clr::println(out, "    $EDITOR: {}", peditor);

  // Display hook status.
  Path hookLocation;
  if (Context::getContext().config.has("hooks.location")) {
    hookLocation = Path(Context::getContext().config.get("hooks.location"));
  } else {
    hookLocation = Path(Context::getContext().config.get("data.location"));
    hookLocation += "hooks";
  }

  heading("Hooks");
  clr::println(out, "     System: {}\n   Location: {}",
               (Context::getContext().config.getBoolean("hooks") ? "Enabled" : "Disabled"),
               static_cast<std::string>(hookLocation));

  auto hooks = Context::getContext().hooks.list();
  if (hooks.size()) {
    unsigned int longest = 0;
    for (auto& hook : hooks)
      if (hook.length() > longest) longest = hook.length();
    longest -= hookLocation._data.length() + 1;

    clr::print(out, "     Active: ");
    int count = 0;
    for (auto& hook : hooks) {
      Path p(hook);
      if (!p.is_directory()) {
        auto name = p.name();

        if (p.executable() &&
            (name.substr(0, 6) == "on-add" || name.substr(0, 9) == "on-modify" ||
             name.substr(0, 9) == "on-launch" || name.substr(0, 7) == "on-exit")) {
          clr::print(out, "{}", (count++ ? "             " : ""));

          clr::println(out, "{:<{}} (executable){}", name, longest,
                       p.is_link() ? " (symlink)" : "");
        }
      }
    }

    if (!count) clr::println(out, "");

    clr::print(out, "   Inactive: ");
    count = 0;
    for (auto& hook : hooks) {
      Path p(hook);
      if (!p.is_directory()) {
        auto name = p.name();

        if (!p.executable() ||
            (name.substr(0, 6) != "on-add" && name.substr(0, 9) != "on-modify" &&
             name.substr(0, 9) != "on-launch" && name.substr(0, 7) != "on-exit")) {
          clr::print(out, "{}", (count++ ? "             " : ""));

          const bool recognized = name.starts_with("on-add") || name.starts_with("on-modify") ||
                                  name.starts_with("on-launch") || name.starts_with("on-exit");
          clr::println(out, "{:<{}}{}{}{}", name, longest,
                       p.executable() ? " (executable)" : " (not executable)",
                       p.is_link() ? " (symlink)" : "", recognized ? "" : "unrecognized hook name");
        }
      }
    }

    if (!count) clr::println(out, "");
  } else
    clr::println(out, "             (-none-)");

  clr::println(out, "");

  // Verify UUIDs are all unique.
  heading("Tests");

  // Report terminal dimensions.
  clr::println(out, "   Terminal: {:o}x{:o}", Context::getContext().getWidth(),
               Context::getContext().getHeight());

  // Check all the UUID references
  auto all = Context::getContext().tdb2.all_tasks();

  bool noBrokenRefs = true;
  clr::println(out, " Broken ref: Scanned {} tasks for broken references:", all.size());

  for (auto& task : all) {
    // Check dependencies
    for (auto& uuid : task.getDependencyUUIDs()) {
      if (!Context::getContext().tdb2.has(uuid)) {
        clr::println(out, "             Task {} depends on nonexistent task: {}", task.get("uuid"),
                     uuid);
        noBrokenRefs = false;
      }
    }

    // Check recurrence parent
    auto parentUUID = task.get("parent");

    if (parentUUID != "" && !Context::getContext().tdb2.has(parentUUID)) {
      clr::println(out, "             Task {} has nonexistent recurrence template {}",
                   task.get("uuid"), parentUUID);
      noBrokenRefs = false;
    }
  }

  if (noBrokenRefs) clr::println(out, "             No broken references found");

  clr::println(out, "");
  report += out.str();
  *output = std::move(report);
  return 0;
}

////////////////////////////////////////////////////////////////////////////////
