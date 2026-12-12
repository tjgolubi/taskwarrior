# TaskWarrior build and validation

[Document map](README.md) · [Workflow](Workflow.md) · [Integration design](CppDesign.md)

Updated December 12, 2026.

## Environment

Validation used MSYS2 GCC 16.2.0 and CMake 4.5 with the Unix Makefiles
generator and Release builds. Both TaskWarrior configurations use
`-std=gnu++23` on MSYS2. The strict-mode `_POSIX_C_SOURCE=200809L` override
was removed from `test_runner` so libstdc++'s `<print>` can see unlocked stdio
declarations. Use the recorded {color} and Corrosion pins in [README.md](README.md).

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
script tests. `ref/AddColor` was rebuilt and tested at `082a5e71b` with matching
pins and a clean checkout. The `ref/Fmt2Std` full pass preceded its commits.
`47c838a84` records the tested changes and the Corrosion revision in use.
Use the following local logs under `build/`.

| Configuration | Build log | C++ tests | Script tests |
| --- | --- | --- | --- |
| `ref/AddColor` | `addcolor-verify-build.log` | `addcolor-verify-cpp.log` | `addcolor-verify-scripts.log` |
| `ref/Fmt2Std` | `fmt2std-verify-build.log` | `fmt2std-verify-cpp.log` | `fmt2std-verify-scripts.log` |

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
`c47800631` reported **11,103 passed, 0 failed, 4 skipped**. `ref/Fmt2Std` reported
**11,171 passed, 0 failed, 4 skipped** with the changes committed as
`b76897d44`. Both runs had existing planned-count warnings in datetime and
UTF-8. Those warnings are separate from the assertion totals. Each build's
`test/all.log` contains TAP output. The command logs are
`retest-addcolor-build.log` and `retest-addcolor-tests.log` in the AddColor
directory and `retest.log` in `build/libshared-fmt2std`.

These are local MSYS2 results. The October CI results for the older FmtColor
integration are historical. See the previous coordination revision
`5c3f84016` for its run links and packaging evidence.
