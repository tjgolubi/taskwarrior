# TaskWarrior build and validation

[Document map](README.md) · [Workflow](Workflow.md) · [Integration design](CppDesign.md)

Updated December 15, 2026.

## December 15 MSYS2 harness validation

| Branch | TaskWarrior full suite | Standalone libshared |
| --- | --- | --- |
| `ref/AddColor` | 33 C++ and 148 script tests passed. The full run used TaskWarrior `70b81c241` with libshared `b96d45568` checked out. The updated `view_test` passed separately with five assertions and an aligned, colored table in TAP comments. | The final saved `src/libshared/err.txt` before the `clr::styled()` change reports 11,055 passed, 0 failed, and 4 skipped. It contains SGR, with no compiler warnings or stray TAP lines found. An earlier run including 20 Python JSON cases reported 11,075 passed. |
| `ref/Fmt2Std` | 33 C++ and 148 script tests passed with the updated `view_test` and libshared harness in the working checkouts based on `e0f3ddf1b` and `e8cbabf7d`. | 11,134 passed, 0 failed, and 4 skipped, including the 20 Python JSON cases. The C++ TAP scan found no stray lines. |

These runs preceded the final `clr::styled()` edits on both branches. The
exact published commit pairs in [README.md](README.md) were verified in Git
and on GitHub. A full test rerun on those exact pairs remains pending.

| Run | Logs |
| --- | --- |
| TaskWarrior `ref/AddColor` | `build/addcolor-b96d455-build.log`, `build/addcolor-b96d455-cpp.log`, `build/addcolor-b96d455-scripts.log`, `build/view-test-tap.log` |
| TaskWarrior `ref/Fmt2Std` | `build/fmt2std-harness-build.log`, `build/fmt2std-harness-cpp.log`, `build/fmt2std-harness-scripts.log` |
| Standalone libshared | `src/libshared/err.txt`, `build/libshared-new-harness.Wbe0NT/test.log`, `build/libshared-fmt2std/fmt2std-harness-test.log` |

## December 14 Cloud validation

Both December 14 branch pairs passed all 33 TaskWarrior C++ tests and 148
script tests. The Cloud run used TaskWarrior/libshared `e0f3ddf1b`/`e8cbabf7d`
for `ref/Fmt2Std` and `70b81c241`/`1d72e3e` for `ref/AddColor`.
Standalone libshared coverage differed.

| Branch | Suites | Passed assertions | Failed | Skipped |
| --- | ---: | ---: | ---: | ---: |
| `ref/Fmt2Std` | 18 including 20 Python JSON cases | 11,137 | 0 | 1 |
| `ref/AddColor` | 17 | 11,058 | 0 | 1 |

Both branches declare 6,661 tests in `datetime.t` and 92 in `utf8.t`.
The corrected plans were checked separately on `ref/AddColor`.

The first `ref/Fmt2Std` run hit a read-only home directory in `fs.t` and
16 date failures during 12:34 UTC. The test computes the day rollover
using 12:34:56 even for inputs with minute precision. The full suite passed
unchanged after that interval with a writable test home. To repeat the run
from the Cloud build directory with the JSON fixtures already staged, use

```bash
cd /workspace/scratch/libshared-build/test
mkdir -p ../test-home ../test-tmp
HOME="$PWD/../test-home" TMPDIR="$PWD/../test-tmp" PYTHONDONTWRITEBYTECODE=1 ./run_all --verbose
```

Cloud logs under `/workspace/scratch/` include `fmt-lib-tests.log` (initial),
`fmt-lib-retry.log`, `fmt-cpp.log`, and `fmt-scripts.log`.

For the isolated C++17 PRs, TaskWarrior's `test/variant_add_test.cpp`
passed a syntax check after the date and duration expectations became
integer literals. All 16 assertions in libshared's `test/list.t.cpp` passed
with integer expectations for the left-only and right-only elements.
See [README.md](README.md) for the separate upstream CI results.

## December 12 MSYS2 environment

Validation used MSYS2 GCC 16.2.0 and CMake 4.5 with the Unix Makefiles
generator and Release builds. Both TaskWarrior configurations use
`-std=gnu++23` on MSYS2. The strict-mode `_POSIX_C_SOURCE=200809L` override
was removed from `test_runner` so libstdc++'s `<print>` can see unlocked stdio
declarations. Use the recorded {color} and Corrosion pins in [README.md](README.md).

At this baseline the build configuration matched across the branches in both repositories.
This includes TaskWarrior's Docker recipes and `INSTALL`, libshared's required
C++23 setting, and the CPack source exclusions for `/build/`, `/target/`, and
`/test/`. A local `ref/AddColor` source archive was checked for the ring build
script, `target.h`, `constant_time_test.c`, and the nested {color} CMake file.
The build and test results below are from initialized checkouts.

## TaskWarrior

From the TaskWarrior root in MSYS Bash, after checking the checkout and pins:

```bash
export PATH=/usr/bin:/home/tjgolubi/.cargo/bin:$PATH
cmake -S . -B build -G 'Unix Makefiles' -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_INSTALL_PREFIX="$PWD/build/local-install"
cmake --build build --target all test_runner --parallel 8
# Populate the workspace-local themes and other resources if needed.
cmake -P build/doc/cmake_install.cmake
mkdir -p "$PWD/build/test-tmp"
export TMPDIR="$PWD/build/test-tmp"
ctest --test-dir build --output-on-failure -j1 -R '[.]cpp$'
ctest --test-dir build --output-on-failure -j8 -E '[.]cpp$'
```

Both configurations passed **181 of 181** CTest entries, with 33 C++ and 148
script tests. The runs used the committed TaskWarrior tips and their pinned
libshared and {color} revisions. Use the following local logs under `build/`.

| Configuration | Build log | C++ tests | Script tests |
| --- | --- | --- | --- |
| `ref/AddColor` | `commit-27c6683ea-build.log` | `commit-27c6683ea-cpp.log` | `commit-27c6683ea-scripts.log` |
| `ref/Fmt2Std` | `commit-ca3bc7464-build.log` | `commit-ca3bc7464-cpp.log` | `commit-ca3bc7464-scripts.log` |

## Standalone libshared

The build directory was `build/libshared-delete-unused` for `ref/AddColor`
and `build/libshared-fmt2std` for `ref/Fmt2Std`. On a new build, the CMake setup
copies the test runner and config. Stage the Python JSON driver, support
packages, and fixtures in that build's test directory to include its 20 cases.

```bash
shared_build="$PWD/build/libshared-delete-unused" # use libshared-fmt2std for ref/Fmt2Std
cmake -S src/libshared -B "$shared_build" -G 'Unix Makefiles' -DCMAKE_BUILD_TYPE=Release
cmake --build "$shared_build" --parallel 8
cp -R src/libshared/test/{json_test.t,basetest,simpletap,json} "$shared_build/test/"
chmod +x "$shared_build/test/json_test.t"
mkdir -p "$shared_build/test-tmp"
TMPDIR="$shared_build/test-tmp" PYTHONDONTWRITEBYTECODE=1 \
  cmake --build "$shared_build" --target test --parallel 8
```

Both runs covered 18 suites including the JSON fixtures. `ref/AddColor` at
`032b0df79` reported **11,075 passed, 0 failed, 4 skipped**. `ref/Fmt2Std` at
`5b507d205` reported **11,134 passed, 0 failed, 4 skipped**. The test logs are
`build/libshared-delete-unused/commit-032b0df-tests.log` and
`build/libshared-fmt2std/commit-5b507d2-tests.log`.

These are local MSYS2 results. The October CI results for the older FmtColor
integration are historical. See the previous coordination revision
`5c3f84016` for its run links and packaging evidence.
