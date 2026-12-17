# edg-backend-v2c report 4: the audit worktree of refs/tmp/m4.6-s4-v2d (2026-12-17)

Outcome: `build/m4.6/s4/audit-v2d` is built and works; its compiled-in `vlibc_source_fixture` directory is `build/m4.6/s4/audit-v2d/tests/vlibc/negative`.

Recipe [R]:
1. `git worktree add --detach build/m4.6/s4/audit-v2d refs/tmp/m4.6-s4-v2d` (= 8c03bfacd49abf749625f24260f09dc556280a28; `git ls-tree HEAD`: src afa589b6..., include 3f01eb41..., as named).
2. Empty `third_party/{edg,silicon,vlibc}` replaced by symlinks to the m4.6 worktree's; `build/edg` and `build/tools` symlinked; `build/toolchain.env`, `build/compilers.stamp` copied; `build/env.sh` = the m4.6 baseline's (`base-wt/build/env.sh`) with the base-wt path rewritten to `audit-v2d` (so CERASTES_ROOT, INCLUDE_DIR, FE, VERIFY name this tree; VLIBC_DIR stays the m4.6 worktree's `third_party/vlibc`).
3. `cmake -S audit-v2d -B audit-v2d/build/cmake -G Ninja -DCMAKE_BUILD_TYPE=Debug -DCMAKE_C_COMPILER=clang-21 -DCMAKE_CXX_COMPILER=clang++-21 -DCERASTES_EDG_SRC=<m4.6>/third_party/edg -DCERASTES_EDG_GEN=<m4.6>/build/edg/src/includes -DCERASTES_OUTPUT_DIR=audit-v2d/build -DCERASTES_VLIBC_DIR=<m4.6>/third_party/vlibc` plus the JAVA, SILICON_JAR, Z3_EXE, CLANG_VERSION, EDG_BASE and the two SYS_INCLUDES values of `build/env.sh` (bootstrap.sh lines 482-487); log `build/m4.6/s4/audit-v2d-build/configure.log`.
4. `flock build/m4.6/build.lock cmake --build audit-v2d/build/cmake -j 8`: rc 0, 1m02s, no warning outside third_party/edg (`build.log` beside the configure log).
5. From inside `audit-v2d` (`. build/env.sh`): `build/cerastes --selftest`: **277 checks passed**. `build/cerastes verify tests/vlibc/string_src.c --std=c23 --cerastes_verify_selftest=silicon_timeout`: rc 3 "Silicon did not finish within 0 seconds" = reaches Viper with no diagnostic; its `.vpr` is **byte-identical** to the one frozen/v2d wrote. `build/cerastes verify tests/vlibc/negative/string_src_memset_sizeof_function_type.c --std=c23 --cerastes_verify_selftest=vlibc_source_fixture --cerastes_verify_selftest=silicon_timeout`: `error #cerastes-byte_range` at line 14, rc 2.

sha256 (`audit-v2d-build/sha256.txt`):
```
4010ed483c550eceb436c879c230c1988697cec102dbfd910e0e431038d0b17b  build/cerastes
e2afb9701d14f72c13f4c16a7a920f1032364e03546a3c3cc27887676d4893e0  build/cerastes-fe
49ee7e95db180cc4dce6fb8387132b3d2f464ef11eeb6ac5470eda4b0ca682c7  build/cerastes-vir-selftest
```
These differ from frozen/v2d's sums (eaba5e09..., fae5fd3a..., e1a5ef79...) as expected for a build in another directory (the compiled-in tree paths differ; the source is the same blob lists); behaviour above is identical. `git status` in the worktree complains only that `third_party/edg` is a symlink (the symlinks are the recipe). No process of mine is running.
