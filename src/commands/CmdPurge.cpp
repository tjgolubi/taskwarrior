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

#include <CmdPurge.h>
#include <Context.h>
#include <Filter.h>
#include <feedback.h>
#include <format.h>
#include <shared.h>

#include <format>

////////////////////////////////////////////////////////////////////////////////
CmdPurge::CmdPurge() {
  _keyword = "purge";
  _usage = "task <filter> purge";
  _description = "Removes the specified tasks from the data files. Causes permanent loss of data.";
  _read_only = false;
  _displays_id = false;
  _needs_confirm = true;
  _needs_gc = true;
  _needs_recur_update = false;
  _uses_context = true;
  _accepts_filter = true;
  _accepts_modifications = false;
  _accepts_miscellaneous = false;
  _category = Command::Category::operation;
}

////////////////////////////////////////////////////////////////////////////////
// Purges the task, while taking care of:
// - dependencies on this task
// - child tasks
void CmdPurge::handleRelations(Task& task, std::vector<Task>& tasks) {
  handleDeps(task);
  handleChildren(task, tasks);
  tasks.push_back(task);
}

////////////////////////////////////////////////////////////////////////////////
// Makes sure that any task having the dependency on the task being purged
// has that dependency removed, to preserve referential integrity.
void CmdPurge::handleDeps(Task& task) {
  std::string uuid = task.get("uuid");

  for (auto& blockedConst : Context::getContext().tdb2.all_tasks()) {
    Task& blocked = const_cast<Task&>(blockedConst);
    if (blocked.hasDependency(uuid)) {
      blocked.removeDependency(uuid);
      Context::getContext().tdb2.modify(blocked);
    }
  }
}

////////////////////////////////////////////////////////////////////////////////
// Makes sure that with any recurrence parent are all the child tasks removed
// as well. If user chooses not to, the whole command is aborted.
void CmdPurge::handleChildren(Task& task, std::vector<Task>& tasks) {
  // If this is not a recurrence parent, we have no job here
  if (!task.has("mask")) return;

  std::string uuid = task.get("uuid");
  std::vector<Task> children;

  // Find all child tasks
  for (auto& childConst : Context::getContext().tdb2.all_tasks()) {
    Task& child = const_cast<Task&>(childConst);

    if (child.get("parent") == uuid) {
      if (child.getStatus() != Task::deleted)
        // In case any child task is not deleted, bail out
        throw std::format(
            "Task '{}' is a recurrence template. Its child task {} must be deleted before it can "
            "be purged.",
            task.get("description"), child.identifier(true));
      else
        children.push_back(child);
    }
  }

  // If there are no children, our job is done
  if (children.empty()) return;

  // Ask for confirmation to purge them, if needed
  std::string question = std::format(
      "Task '{}' is a recurrence template. All its {} deleted children tasks will be purged as "
      "well. Continue?",
      task.get("description"), children.size());

  if (Context::getContext().config.getBoolean("recurrence.confirmation") ||
      (Context::getContext().config.get("recurrence.confirmation") == "prompt" &&
       confirm(question))) {
    for (auto& child : children) handleRelations(child, tasks);
  } else
    throw std::string("Purge operation aborted.");
}

////////////////////////////////////////////////////////////////////////////////
int CmdPurge::execute(not_null<styled_text*>) {
  int rc = 0;
  std::vector<Task> tasks;
  bool matched_deleted = false;

  Filter filter;
  std::vector<Task> filtered;

  // Apply filter.
  filter.subset(filtered);
  if (filtered.size() == 0) {
    Context::getContext().footnote("No tasks specified.");
    return 1;
  }

  for (auto& task : filtered) {
    // Allow purging of deleted tasks only. Hence no need to deal with:
    // - unblocked tasks notifications (deleted tasks are not blocking)
    // - project changes (deleted tasks not included in progress)
    // It also has the nice property of being explicit - users need to
    // mark tasks as deleted before purging.
    if (task.getStatus() == Task::deleted) {
      // Mark that at least one deleted task matched the filter
      matched_deleted = true;

      std::string question;
      question = std::format("Permanently remove task {} '{}'?", task.identifier(true),
                             task.get("description"));

      if (permission(question, filtered.size())) handleRelations(task, tasks);
    }
  }

  // Now that any exceptions are handled, actually purge the tasks.
  for (auto& task : tasks) {
    Context::getContext().tdb2.purge(task);
  }

  if (filtered.size() > 0 and !matched_deleted)
    Context::getContext().footnote(
        "No deleted tasks specified. Maybe you forgot to delete tasks first?");

  feedback_affected("Purged {} task.", "Purged {} tasks.", tasks.size());
  return rc;
}

////////////////////////////////////////////////////////////////////////////////
