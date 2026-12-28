# edg-backend-A, briefing 1: Step 0's scratch drivers, the header sweep, the value probe, the global namespace

Read first: S/briefings/common.md; the plan's "What the planning measured" and section 3, "Step 0"; planning/README.md, "Trees and
drivers", 1, 2 and "The global namespace". Role name for paths: edg-backend-A. You edit no file of the repository in this task.
The bootstrap of W runs or has run (S/bootstrap.log): wait until build/env.sh exists and the log ends without an error.

**Goal.** The planning measured on an older commit with the EDG pin 9a224d16f2. The pin is now 27b2162025 and packages may have
moved. Repeat the measurements on the base, and make the drivers that the il-analyst compares.

1. **Drivers first (he waits for them).** A frozen tree of f292611d16 at S/base-tree (git archive, third_party/edg, silicon and
   vlibc as in W; not a git worktree unless run_tests.py's discovery needs one). A copy of vlibc 3d992b4 with the exact forwarder at
   S/vlibc-exact: apply the change of tools/vlibc-exact/ to this pin's stdlib.h and string.h (they were made from an older pin: do
   not copy the two files), add cstdlib, and tools/vlibc_contracts-spike.diff in the scratch tree only. Then, by re-pointed copies of
   conf.sh or conf3h.sh, four builds, driver and cerastes-fe each, in S/bin/:
   base-v1 (libc++ 21, vlibc as pinned: must behave as W/build/cerastes), x-v1, x-s16, x-s15 (exact vlibc; libc++ 21, libstdc++ 16, 15).
   Take the directory lists from EDG's own scrape tool as bootstrap.sh section 6 does, not from the old scripts; report a difference.
   Write S/bin/README last (what each file is, its sha256): it is the sign that they are ready.
2. **Header sweep** (sweep.sh): every top-level standard header alone, for libc++ 21, libstdc++ 16 and 15. Expected: 107, 117 and 111
   clean, none with an error or a warning.
3. **libstdc++ 14** (question 2124), as CI's ubuntu-24.04 profiles have it (scripts/ci_toolchains.toml, scripts/ci-linux.sh): start an
   ubuntu:24.04 container with `docker run --init`, named cxxlib-s1-gcc14, install what the profile installs, copy its /usr/include
   (the C++ and the C headers) to scratch, and run the sweep, the value probe and the fingerprint on that list with clang 21's own
   directory where the profile has it. The compilers' side runs in the container. Remove the container and its image when done.
4. **The value probe** (values.cpp, asserts.py): 598 values per library and compiler; each printed value read as a static assertion
   by the front end, clang 21 and g++. Expected over libstdc++ 16, 15 and 14: the front end gives every row the compilers' verdict.
   **Add rows** (your copy): comparisons of wide strings in constant expressions, by std::wstring_view::compare, operator<, and
   std::char_traits<wchar_t>::compare and ::lt, with characters below and above 0x7fffffff and with L'\xffffffff'; the same for
   char, char8_t, char16_t and char32_t; std::char_traits<...>::length and ::find. Reason: EDG bug 0043 (internal/edg_bugs/0043-*.md):
   __builtin_wmemcmp, __builtin_wcscmp and __builtin_wcsncmp compare wchar_t as unsigned in the front end. We need to know whether a
   library reaches them in a constant expression. Say for each differing row which reader is alone, and make the smallest program.
5. **The global namespace** (tools/fp/run.py): the 13 include forms for `<stdlib.h>`/`<cstdlib>` in g++, clang and the drivers.
   Expected: planning/README.md's table, equal in all 13 for x-v1, x-s16, x-s15 (and 14).

**Stops (report at once, go on with the rest):** a header that no longer parses, a row on which the front end differs from a compiler
over libstdc++, a fingerprint that differs.
**Your share:** builds at 12 jobs niced; front-end runs at 8 workers; no prover.
