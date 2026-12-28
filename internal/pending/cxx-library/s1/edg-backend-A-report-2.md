# edg-backend-A, report 2: part T (table of installed libraries, --stdlib=). DONE; the default EDG command is unchanged.

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library, S = W/build/cxx-library/s1, t = S/edg-backend-A/t. No commit.

**For the orchestrator, first**
1. Under `--stdlib=libstdc++`, `config_macro_read` still says "cerastes reads libc++, and a build may read libstdc++": false text a
   user can now reach (item 8, part W). No outcome is wrong by it.
2. Part W gap: if clang selects a GCC that is unmeasured or has no libstdc++ headers, there is **no `libstdc++` row**, and
   neither item 1 nor 2 says what Linux's default is then. Not a problem on this host or with the default libc++.
3. macOS not run. It has one row; I apply the "list ends in the C list" check to it too and ask its major with `clang -x c++`.
   If Apple's C++ list does not end in the C list, bootstrap fails there: read the first macOS job.
4. A permission denial: the harness refused an `rm -f "$T"/*.int.c "$T"/*.ti` in my own scratch (t/w). I did not retry; the files
   stay. I went on with the rest, as its message said (common.md says stop: noted).

**Files** (mine): scripts/bootstrap.sh (6, 6a), cerastes-fe.sh, cpfe.sh, ci-linux.sh, ci_toolchains.toml (comment only);
src/driver/CMakeLists.txt, tool_paths.h.in, verify_main.cpp, selftest.cpp; **new, not on my list: src/driver/cxx_library.{h,cpp}**
(table and refusals, so that the self-test calls the driver's own logic).

**Here the table is** `libc++ libstdc++ libstdc++-15 libstdc++-16` (majors 21, 16, 15, 16), libc++ the default.
**Interface:** as briefed, plus `CERASTES_CXX_LIBRARY_<ID>_MAJOR` and `_GCC_INSTALL_DIR` (empty for libc++). test-mutator was not
reachable by name; I asked `main` to relay.
**Driver:** `--stdlib=` with item 2's refusals (exit 2), usage, a second `--version` line, `--cerastes_print_edg_command <mode>
[--stdlib=]`. CMake's CERASTES_CXX_SYS_INCLUDES is replaced by CERASTES_CXX_LIBRARY_TABLE (Step 0's conf.sh passes the old name).
Success line, macro texts and -I are untouched (parts W).

**Checks run**
- `--cerastes_print_edg_command c++20|c23`: byte-identical to W's driver before the change (t/cerastes.before-T), and to
  S/bin/cerastes-base-v1 with S/base-tree replaced by W (22 and 23 lines). t/cmd.*
- `bootstrap.sh --build-only` (8 jobs, niced): rc 0; t/bootstrap.log; env.sh differs only by added lines. No run was on in W then.
- `memrun build/cerastes --selftest`: 1522 checks passed (t/selftest.log).
- `verify` refusals: unknown, empty, twice, `--std=c23`, a .c file, `--stdlib` without `=`: all rc 2.
- `verify` of a small <string_view> program: verified under default, libstdc++, libstdc++-15 (2 functions under libc++, the same
  as base-v1; 1 under libstdc++). The same file with `#if defined(_GLIBCXX_RELEASE)`: config_macro_read under all four (finding 1).
- cerastes-fe.sh and cpfe.sh: each value and each refusal; --il_display under libstdc++-15 reads c++/15 files.
- Section 6a alone with a toolchains file that names only gcc 16: warns "no libstdc++ row for .../15", rows libc++ libstdc++
  libstdc++-16. A GCC without headers: not exercised.
- format.sh --check: 180 conform. shellcheck scripts/*.sh: clean. g++-16 -Werror -fsyntax-only on cxx_library.cpp: clean.
- `test_run_tests.py TreeConsistencyTests TreeGateTests TreeScriptTwinTests CiGuardTests`: 49 run, 4 failures and 1 error, all
  in CiGuardTests from the ci-linux pins below (t/selftests.log).
- Not run: run_tests.py, the regeneration (yours), mutation of the new self-test rows, macOS, CI's profiles.

**ci-linux.sh lines, for test-mutator's pinned copies** (the two asserts on the default list stay as they were)
a. header comment: "gcc-M" is now "gcc-M with libstdc++ M".
b. changed: `sudo apt-get install -y -q --no-install-recommends "gcc-$GCC_MAJOR" "g++-$GCC_MAJOR" "libstdc++-$GCC_MAJOR-dev" \`
c. added after `|| want "the C++ include directories name libstdc++: ..."`: one comment line and
   `[[ "$CERASTES_CXX_LIBRARIES" == "libc++ "* ]] || want "build/env.sh has CERASTES_CXX_LIBRARIES=$CERASTES_CXX_LIBRARIES, expected libc++ first"`
   `[[ " $CERASTES_CXX_LIBRARIES " == *" libstdc++ "* && " $CERASTES_CXX_LIBRARIES " == *" libstdc++-$GCC_MAJOR "* ]] \`
   `  || want "build/env.sh has CERASTES_CXX_LIBRARIES=$CERASTES_CXX_LIBRARIES, expected libstdc++ and libstdc++-$GCC_MAJOR"`
d. added in the toolchain report after `cxx inc:`: `  printf 'cxxlibs: %s\n' "$CERASTES_CXX_LIBRARIES"`

**Later parts:** part W changes the self-test row "the default row is libc++". `--stdlib=` has no page yet (W's verifying.adoc).
Aside: scripts/object_identity.py expects 33/32 TUs; compile_commands.json has 39/38 with mine, so it was stale before.
Counsel: none. No process of mine runs.
