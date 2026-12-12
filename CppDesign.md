# TaskWarrior integration design

[Document map](README.md) · [Workflow](Workflow.md) · [Build and test](BuildAndTest.md)

Updated December 12, 2026.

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

## Output paths to bring together

| Area | `ref/AddColor` | `ref/Fmt2Std` |
| --- | --- | --- |
| Command result | `std::string&` | `Command::styled_text`, passed as `not_null<styled_text*>` |
| Output | Standard `FILE*` output with `std::print` and `std::println` | {color} print APIs render styled results at the destination |
| Formatting and rendering | Clipped floating-point formatter and associated report changes | Styled command rendering, background and wrapping changes, and distinct formatting and test-harness changes |
| Other changes to compare | Exact numeric and output behavior in the current branch | TDB2 modify-operation count correction and regression fixture |

In `ref/Fmt2Std`, `Context` selects a public `sgr_writer<char>` with a
`scoped_style_writer` when `_forcecolor` is enabled. The pinned {color}
default writer emits plain text to non-terminal destinations. Explicit
selection preserves SGR for redirected output when requested. The old internal
`enable_sgr` and `force_tty` calls were removed. Color command, color rules,
and diagnostics tests exercised the updated path.

## Deferred work

Terry intends to converge the two working lines later. Compare current branch
tip diffs in both repositories before deciding what to carry over. Retain
coverage for clipped numbers, background and wrap behavior, both output
destinations, redirected output with and without `_forcecolor`, and the TDB2
operation count. Whether the result should use identical trees or shared
history remains open.

TaskWarrior's `try/AddColor` was rebased onto `ref/AddColor`. Its WIP commit
`da61c39f9` pins the tested libshared `ref/AddColor` revision `c47800631`.
Libshared's own `try/AddColor` remains a separate WIP line. The rebased
TaskWarrior WIP build is unverified.
