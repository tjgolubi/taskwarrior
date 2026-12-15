# TaskWarrior / {color} coordination

Updated December 15, 2026.

Read this file, [Workflow.md](Workflow.md), [CppDesign.md](CppDesign.md), and
[BuildAndTest.md](BuildAndTest.md) before acting. Terry's latest instructions
and the checked-out source take precedence. Make changes only on an explicit
imperative instruction. Statements of intent are discussion.

## December 15 handoff

GitHub confirmed these tips in `tjgolubi/taskwarrior` and `tjgolubi/libshared`.
Each TaskWarrior commit pins the corresponding libshared commit.

| Branch | TaskWarrior | libshared |
| --- | --- | --- |
| `ref/Fmt2Std` | `316352f93` | `4f3c6da1e` |
| `ref/AddColor` | `c42eb265d` | `26a00c722` |

Both branches share the [styled C++ TAP harness and diagnostic handling](CppDesign.md).
Both MSYS2 working checkouts were on `ref/AddColor` at the handoff.
The {color} and Corrosion pins match the December 12 baseline.
See [BuildAndTest.md](BuildAndTest.md) for the revisions exercised on MSYS2 and Cloud.

## Upstream numeric test fixes

The separate `pr/NumStringTest` branches
isolate two numeric expectation fixes apiece from the broader refactor.

| Upstream PR | Base | Signed-off head | Checks on December 14 |
| --- | --- | --- | --- |
| [TaskWarrior #4259](https://github.com/GothenburgBitFactory/taskwarrior/pull/4259) | `develop` | `d00ad8e1c` | 14 passed, 3 skipped |
| [libshared #146](https://github.com/GothenburgBitFactory/libshared/pull/146) | `master` | `ac6daa8` | 12 passed, including DCO |

Both PRs were open and mergeable with no comments or reviews at the check.
Keep `try/AddColor` for reference only. The two development lines remain separate.

## December 12 MSYS2 baseline

Both configurations built and passed the full TaskWarrior suite on MSYS2.
They are parallel lines of development. Terry intends to bring them together
later. Preserve both configurations until he directs the next change.

| Configuration | TaskWarrior commit | Libshared commit | TaskWarrior tests | Standalone libshared assertions |
| --- | --- | --- | --- | --- |
| `ref/AddColor` | `27c6683eaba0db8c7427b6530248fde9a77da34b` | `032b0df79f627209d0db1c22e01794efdd351500` | 33 C++ and 148 scripts passed | 11,075 passed, 0 failed, 4 skipped |
| `ref/Fmt2Std` | `ca3bc7464b10a6950233a5d7fd1d7872a853cc1c` | `5b507d205d58cfb953e23d8126a816dc3f0c228f` | 33 C++ and 148 scripts passed | 11,134 passed, 0 failed, 4 skipped |

Both libshared commits pin `ext/color` at
`3fa0c46ac168a92773623a967a3f7049f53ae07c`. Both TaskWarrior commits pin
Corrosion at `39746f63d046d055e04c2ad3668248d7507cfd1e`. On December 12 the
GitHub connector confirmed all four tips on `tjgolubi/taskwarrior` and
`tjgolubi/libshared` matched the tested commits above. Both local checkouts
were on `ref/Fmt2Std`. Check the active branches and pins before building
from a working checkout.

Both branches use {color} printing and share the build configuration.
`ref/AddColor` carries command results as strings with embedded ANSI escapes.
`ref/Fmt2Std` carries styled text through command rendering and applies the
styles at the output destination. See [CppDesign.md](CppDesign.md) for the
remaining differences and [BuildAndTest.md](BuildAndTest.md) for the test logs.

## Paths and history

- `^/` means `~/prj/taskwarrior` under MSYS2.
- `^/coord/` is the `doc/Coord` coordination worktree.
- `^/src/libshared` is the libshared submodule.
- `^/src/libshared/ext/color` is the pinned {color} submodule. The sibling
  `~/prj/color` is a separate development checkout.
- `pr/*` branches back submitted upstream pull requests. `try/AddColor`
  contains historical work in progress and `ref/Cpp23` is an older development branch.

The October `color-dev` integration used nested FmtColor and C++17. Its
design and CI evidence are recorded in the previous coordination revision
`5c3f84016`. The two December configurations use standalone {color} and C++23.
