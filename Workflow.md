# Workflow

[Document map](README.md) · [Integration design](CppDesign.md) · [Build and test](BuildAndTest.md)

Updated December 15, 2026.

## Authorization

Terry uses the imperative mood to authorize work. Statements of intent,
observations, and pasted shell commands or output are discussion unless Terry
explicitly instructs the agent to act. A request to check or review authorizes
read-only inspection. An instruction to build or test authorizes that operation
and its scoped verification. Explain intended edits before making them.
Re-read saved files when Terry is editing concurrently.

Commits, amends, branch switches, merges, rebases, deletions, pushes, and
fetches require authorization for the operation. A request for a commit
message asks for text. An instruction to update coordination documents
authorizes edits to the existing worktree. Terry ordinarily handles publication.

## Worktrees and dependency pins

`^` and `taskwarrior:` mean `~/prj/taskwarrior`, at
`C:/msys64/home/tjgolubi/prj/taskwarrior` or
`/home/tjgolubi/prj/taskwarrior`. Expand these names in shell commands.
The `doc/Coord` branch lives in the separate `^/coord/` worktree.
Use MSYS2 Git for `git -C coord status` and `git -C coord diff`.
Its worktree metadata uses MSYS paths. Keep the coordination worktree outside
the disposable `build/` tree.

The temporary common-build worktrees for TaskWarrior and libshared have been
removed. The main checkout and its libshared submodule were both on
`ref/AddColor` at the December 15 handoff. The `coord` and `bugs` worktrees
are still registered.

The Cloud checkout at `/workspace/taskwarrior` has no registered coordination
worktree. Check `git worktree list` in the relevant repository before assuming
the MSYS2 layout applies. Do not create a worktree or stash without instruction.

Use `git commit -s` for DCO sign-off **only on `pr/*` branches**.
Use ordinary commits on all other branches, including `ref/*` and `doc/Coord`.
Keep `try/AddColor` for reference only.

The two `pr/NumStringTest` branches are independent. The TaskWarrior PR
retains its original libshared pin. Keep the libshared list test fix in its
own PR.

TaskWarrior and libshared have separate commits. Check both branch names and
the recorded gitlinks before building, switching, or updating submodules. A
local build compiles the files on disk and can succeed with mismatched pins.
Recursive submodule initialization checks out recorded commits and can detach
a development branch. When an authorized change spans the repositories, commit
libshared first and record its new gitlink in TaskWarrior. A change to the
nested {color} pin belongs in libshared first. The sibling `~/prj/color`
checkout is independent.

The checked-in nested dependency path is `src/libshared/ext/color`.
Terry prefers `ext` as the dependency directory name. Treat `pr/*` branches as
potentially backing open upstream PRs during any branch cleanup.

## Git tools and MSYS2

Use the GitHub connector for remote GitHub work, including branch-tip checks
and pull request status. Use MSYS2 Git for local repository operations,
including read-only checks. Invoke `/usr/bin/git` in MSYS2 or
`C:/msys64/usr/bin/git.exe` from PowerShell. Avoid Windows Git, including the
bundled executable found by PowerShell's default PATH.

Use the MSYS2 build tools. MSYS executables may need approved execution when
the sandbox blocks shared-memory startup. For Bash automation use
`bash --noprofile --norc` and set PATH for the command. The TaskWarrior Rust
build uses `/home/tjgolubi/.cargo/bin`.

The TaskWarrior checkout was re-created under case-sensitive NTFS directories.
TaskWarrior, libshared, nested {color}, GoogleTest, and Corrosion use local
`core.ignorecase=false`. The `coord` and `bugs` worktrees share TaskWarrior's
setting. `core.ignorecase` was unset globally at the last check. Check the NTFS
flag before changing Git settings in another checkout.

{color} tracks both `Color.md` and `color.md` in
`doc/ref/color/colors`. Both pages must exist for the docs build to resolve
its links. An older `core.ignorecase=true` caused Git to report an apparent
modification even though both files matched their committed blobs. The local
config correction resolved the status report.

Use isolated test configuration and data. Run TaskWarrior C++ tests serially.
Script tests can run in parallel. Review complete logs before reporting results.
Keep validation tied to the tested checkout and distinguish it from CI.
