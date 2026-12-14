# TaskWarrior integration design

[Document map](README.md) · [Workflow](Workflow.md) · [Build and test](BuildAndTest.md)

Updated December 14, 2026.

## Shared baseline

Both branches require C++23 and build standalone {color} from libshared's
`ext/color` submodule. TaskWarrior builds a selected set of libshared sources
through its own CMake target and adds the same nested {color} checkout directly.
The common {color} revision includes Unicode support and styled-text
`transform` and `for_each`. Consult the pinned source for current APIs.

Both libshared variants now omit Args, Composite, the libshared Lexer and its
standalone lex program, Log, Msg, Packrat, PEG, Palette, SAX, Tree, and the IP
parser. The stale `json::SAX` and IP parser declarations were also removed.
The regular JSON API and tests remain. TaskWarrior keeps its own lexer and
`lex` executable. The build and tests cover the remaining TaskWarrior-facing
library surface. Prefer readable named styles and fluent composition when
equally clear. Preserve actual output destinations and newline behavior.

Both branches use `std::format` for ordinary unstyled formatting and {color}'s
`print` and `println` for output migrated to {color}. The shared formatting
code includes `clipped.h` and `clipped.cpp` for Julian dates, urgency, and report
columns. Both branches removed the legacy positional formatter, the unused
global `format` overloads, `formatHex`, `commify`, `formatBytes`,
`rightJustifyZero`, and `formatTime`. TaskWarrior's `Lexer::commify` is a
separate function.

Both `File::write` overloads now agree and use {color}'s stream printing APIs.
Both confirmation handlers in TaskWarrior and libshared write a literal to
stderr on Ctrl+C and exit with status 1. They use `write`, with `_write` for
libshared's Windows CRT path. Both branches also agree on C++20 and C++23
detection in `cppCompliance()`.

## Output paths to bring together

| Area | `ref/AddColor` | `ref/Fmt2Std` |
| --- | --- | --- |
| Color representation | Libshared `Color` wrapper and adapters | Libshared `Color` aliases `tjg::color::text_style` |
| Command result | `std::string&` carries pre-rendered ANSI escapes | `Command::styled_text`, passed as `not_null<styled_text*>`, renders at the destination |
| `Configuration::set` | Uses `std::to_string` for integers and clipped formatting for floating-point values | Uses plain `std::format` for numeric values |

In `ref/Fmt2Std`, `Context` selects a public `sgr_writer<char>` with a
`scoped_style_writer` when `_forcecolor` is enabled. The pinned {color}
default writer emits plain text to non-terminal destinations. Explicit
selection preserves SGR for redirected output when requested. The old internal
`enable_sgr` and `force_tty` calls were removed. Color command, color rules,
and diagnostics tests exercised the updated path.

Other diffs remain in the color parser, table and wrapping output, contributor
docs, and diagnostic printing. Compare rendered output when combining these
changes. For example, the blue legend sample differs in its SGR encoding
(`38;5;4` and `34`).

## Shared C++ tests and diagnostics on both branches

`Pig::dump()` returns `tjg::color::styled_text`. It escapes the matched and
unmatched fragments with `tjg::backslash_escape`, styles them separately,
and appends the cursor position and input length. C++ literals use `\x1b`
for ESC in terminal sequences and `\x07` for BEL in the window title.

TaskWarrior's `test_runner` compiles `src/libshared/test/test.cpp` and
includes the matching `test.h`. Maintain the harness in libshared. Keep
`notok()` for existing callers. The comparison overloads share lazy diagnostic
construction. `ok()` invokes `on_fail` for a failed condition or a TODO case.

Style the description after the TAP separator. Keep the result keyword,
number and trailing `# SKIP` or `# TODO` directive free of styling.
Test authors supply single-line descriptions and TAP-safe callback output.
The lexer tests escape generated token descriptions with
`tjg::backslash_escape`. The harness uses default `tjg::trim` in `diag()`.
Pig tests use `pig.dump().text_view().contains(str)` to search the visible
text independently of its styling. The dump itself retains the styles.

## Deferred work

Terry intends to converge the two working lines later. Compare current branch
tip diffs in both repositories before deciding what to carry over. Retain
coverage for clipped numbers, background and wrap behavior, both output
destinations, and redirected output with and without `_forcecolor`. Whether
the result should use identical trees or shared history remains open.

The earlier `try/AddColor` rebase produced TaskWarrior WIP commit `da61c39f9`
with libshared pinned at `c47800631`. Libshared's `try/AddColor` was a separate
WIP line. The test results in this revision cover the published `ref/*` pairs.
