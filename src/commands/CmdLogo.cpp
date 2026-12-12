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

#include <CmdLogo.h>
#include <Context.h>
#include <util.h>

#include <tjg/color.hpp>

////////////////////////////////////////////////////////////////////////////////
CmdLogo::CmdLogo() {
  _keyword = "logo";
  _usage = "task          logo";
  _description = "Displays the Taskwarrior logo";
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
int CmdLogo::execute(std::string& output) {
  static const char* data[] = {".........ABDEF",
                               ".......BDILNMM",
                               ".....ACJNLHFEE",
                               "....AFMMFDEEEE",
                               "...AFOIDEEEEDD",
                               "..AFOHDEEEDIOR",
                               "..DMIDEEEEOXXX",
                               ".BJMDEEEDMXXXX",
                               ".ENFEEEEFVXXXX",
                               "BILDEEEEJXXXXX",
                               "DLHEEEEDLXXXXX",
                               "GMFEEEEDKXXXXX",
                               "GMEEEEEEGTIKOR",
                               "GMEEEEEEETODDD",
                               "GMEEEEEEETXRGE",
                               "GMEEEEEEFVXXSE",
                               "ENFEEEEEHWXXUE",
                               "CLHEEEEDLXXXUE",
                               "AILDEEEDRXXXUE",
                               ".DNFEEEEPXXXUE",
                               ".BJMDEEEEPXXUE",
                               "..DMIDEEEDLXUE",
                               "..AFOHDEEEDHME",
                               "...AFOIDEEEEDE",
                               "....AFMMFDEEEE",
                               ".....ACJNLHFEE",
                               ".......BDILNMM",
                               ".........ABDEF",
                               ""};

  if (!Context::getContext().color())
    throw std::string("The logo command requires that color support is enabled.");

  std::string indent(Context::getContext().config.getInteger("indent.report"), ' ');
  output += optionalBlankLine();

  namespace clr = tjg::color;

  for (int i = 0; data[i][0]; ++i) {
    const auto line = data[i];
    output += indent;

    for (int j = 0; j < 14; ++j) {
      auto value = static_cast<int>(line[j]);
      if (value == '.')
        output += clr::sgr_reset();
      else
        output += clr::to_sgr(bg(clr::gray{value - 'A'}));
      output += "  ";
    }

    for (int j = 13; j >= 0; --j) {
      auto value = static_cast<int>(line[j]);
      if (value == '.')
        output += clr::sgr_reset();
      else
        output += clr::to_sgr(bg(clr::gray{value - 'A'}));
      output += "  ";
    }

    output += clr::sgr_reset();
    output += '\n';
  }

  output += optionalBlankLine();
  return 0;
}

////////////////////////////////////////////////////////////////////////////////
