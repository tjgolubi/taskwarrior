# TaskWarrior / {color} coordination

Updated December 12, 2026.

Read this file, [Workflow.md](Workflow.md), [CppDesign.md](CppDesign.md), and
[BuildAndTest.md](BuildAndTest.md) before acting. Terry's latest instructions
and the checked-out source take precedence. Make changes only on an explicit
imperative instruction. Statements of intent are discussion.

## Two working configurations

Both configurations built and passed the full TaskWarrior suite on MSYS2.
They are parallel lines of development. Terry intends to bring them together
later. Preserve both configurations until he directs the next change.

| Configuration | TaskWarrior commit | Libshared commit | TaskWarrior tests | Standalone libshared assertions |
| --- | --- | --- | --- | --- |
| `ref/AddColor` | `082a5e71b34d4b89ff96e5923139f92bd17691e3` | `c47800631dff72bc9dcc84dc31f349fd54d1cb73` | 33 C++ and 148 scripts passed | 11,103 passed, 0 failed, 4 skipped |
| `ref/Fmt2Std` | `47c838a843186eec24c6c9d7d408845fc5b324b8` | `b76897d441ed4210dfbf0c4c1c9ac3e74461245d` | 33 C++ and 148 scripts passed | 11,171 passed, 0 failed, 4 skipped |

Both libshared commits pin `ext/color` at
`3fa0c46ac168a92773623a967a3f7049f53ae07c`. Both TaskWarrior commits pin
Corrosion at `39746f63d046d055e04c2ad3668248d7507cfd1e`. At the December 12 ref
check, TaskWarrior's `ref/AddColor` was two commits ahead of its tracking ref
and libshared's was one ahead. The TaskWarrior local branch is now
`ref/Fmt2Std`. The libshared local branch still appears as `Fmt2Std`.
Both track `origin/ref/Fmt2Std` and are one commit ahead. Check the active
branches and pins before building from a working checkout.

`ref/AddColor` keeps string-based command results and uses standard
`FILE*` printing. `ref/Fmt2Std` carries styled text through command rendering and
uses {color} printing. See [CppDesign.md](CppDesign.md) for what remains to bring
together and [BuildAndTest.md](BuildAndTest.md) for the evidence behind the table.

## Paths and history

- `^/` means `~/prj/taskwarrior` under MSYS2.
- `^/coord/` is the `doc/Coord` coordination worktree.
- `^/src/libshared` is the libshared submodule.
- `^/src/libshared/ext/color` is the pinned {color} submodule. The sibling
  `~/prj/color` is a separate development checkout.
- `pr/*` branches back submitted upstream pull requests. `try/AddColor`
  contains work in progress and `ref/Cpp23` is an older development branch.

The October `color-dev` integration used nested FmtColor and C++17. Its
design and CI evidence are recorded in the previous coordination revision
`5c3f84016`. The two December configurations use standalone {color} and C++23.
