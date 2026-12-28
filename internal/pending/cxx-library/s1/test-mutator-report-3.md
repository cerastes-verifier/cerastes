# test-mutator (second instance), report 3: jobs 2 and 3. DONE against record 0083 item 4 as it stands (2139, 2141); uncommitted.

**Outcome.** The check is green (757 forms, 4235 runs, 36 s with 8 workers) and part P's tests pass with the prover (36 of 36 runs).
Both were run on **my own copy of vlibc with 2141 applied** (`test-mutator/vl-2141`), not on edg-backend-B2's: at 02:50 vlibc-cstdlib
held neither 2139's `_STDLIB_H` line nor 2141, and `frozen/p-v1` had no README. Driver: c1-wt's objects, vlibc path swapped.

## check.sh is red until these two
1. **Your word needed:** `scripts/test_check_parts.py` `DEFAULT_COMMANDS` pins check.sh's command list; it needs
   `"python3 scripts/shim_fingerprint.py --all",` after `"scripts/check_vlibc_headers.sh",`. Two tests fail without it (run: 73 of 75).
   It is an expected value of an existing test, so I did not edit it.
2. vlibc's pin must move in the same commit: on the pin the check has 35,921 differences, the new tests and self-test fail.

## Files of part P from me
- `scripts/shim_fingerprint.py`, `scripts/test_shim_fingerprint.py` (new); `scripts/check.sh` (stage "edg configuration");
  `scripts/run_selftests.py` (SUITES).
- `tests/vlibc/`: 28 new files (std::malloc/free and abs through `<cstdlib>` and `<stdlib.h>`; VLIBC_CSTDLIB; each library's guard;
  the pass-through macro; vlibc's guards; offsetof and unreachable), tied ones `platform: linux`; `negative/reject_guard_defined_before_stdlib.c`
  is now `// c-only:` (2120), expect line unchanged. All twin lines confirmed by the prover.
- `scripts/test_run_tests.py`: no part P edit. Its diff is job 1's class and STDIN_ONLY_TAGS entry (the 2129 commit).

## The check
- Red: any unlisted difference. A listed one that no longer occurs is red on the reference toolchain (Linux, clang 21, g++ 16), printed
  elsewhere. 2130's class is one reason, listed per guard and row family: `_STDLIB_H`, `_STRING_H`, and the pairs `_LIBCPP_STDLIB_H` +
  `_STDLIB_H`, `_LIBCPP_STRING_H` + `_STRING_H` (there the several hundred names of libc++'s `<stddef.h>` count as one, both directions).
- Self-test 26 OK; 26 mutants of the script killed. Each faulty shim is red (plain forwarder; as approved; record's first text; guard
  alone, B2's freestanding route; a name test; guard before include_next; whole `<stddef.h>`; part without the platform's header; macro
  left set). Six faulty vlibcs compiled into a driver: part P's tests catch each (4 to 10 runs fail).

## Findings
1. **The "unconditional #undef" fault cannot be made red:** libstdc++'s `<cstdlib>` (15, 16 read) undefines
   `_GLIBCXX_INCLUDE_NEXT_C_HEADERS` itself before the forwarder's lines. Record 0083 item 4 (a)'s "so it never undefines what the
   program ... defined" has no effect behind `<cstdlib>`; the tests claim the macro undefined there, as every build has it.
2. **macOS was never run;** expect a first red list in the `static` job. Counsel found, by reading only, an older unsound gap there:
   the SDK's `<string.h>` makes `memcpy`, `memset`, `strcpy` macros in the build and verify's does not (`-D_FORTIFY_SOURCE=0`, 0075
   item 14), so `#ifdef memcpy` takes another arm. The script has no entry for it. g++ 14's `f128` names are listed by pattern, unrun.

## Owed after B2's vlibc
Rerun `shim_fingerprint.py --vlibc /home/matt/Documents/cerastes/vlibc-cstdlib --all`, the self-test (two of its edits match the exact
2141 line `#if defined(_STDLIB_H) || defined(_STDLIB_H_)` and say so if it differs), and `test-mutator/kill.py`.
Not run: check.sh, run_selftests.py, the tests through run_tests.py (B2's runner was live), macOS. The native-ok compiles were run by hand
(31 compiles, clang 21 and gcc 16, the documented flags): one warned on `abs(1L)`, fixed to ask `div`, then both clean and verified again.

## Counsel: 1 of 2 (`counsel-test-mutator-2.md`), followed
macOS: run there, stale red on the reference only; drop `-D_FORTIFY_SOURCE` into the source. The `<stddef.h>` names as one, under four
conditions. Leaks per guard and row; no macro comparison where no reader compiles. No process of mine runs.
