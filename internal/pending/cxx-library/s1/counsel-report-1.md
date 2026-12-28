# Counsel (Opus) report 1: Commit 1, and the forwarder's text (saved by the orchestrator from the hand-back)

**A: proceed after the changes (items 1 and 2 below). B: my opinion is a fifth option, a guard that tests whether the library's `<cstdlib>` was really read; option 1 still lets a wrong program through.**

S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s1

## A. Commit 1 (refs/tmp/cxxlib-s1-c1 = 3b408fbb49)

1. **Blocking, a log entry or a run.** Plan §6 asks for the self-test pool (`run_selftests.py`) at each commit that touches `scripts/`. I found no run of it.
   - What ran on the candidate: 50 tests (c1-checks.log). In W: Hermetic and BootstrapGitEnvironment, 5 OK (c1-boot-W.log).
   - test-mutator lists the lint, walker_oracle, viper_tokens, lintcmp, object_identity and check_paths suites as not run. Several scripts import `run_tests.py`.
   - Run the pool once, or log the deviation as owed to the close's `check.sh`.
2. **Blocking, owner's.** Question 2137 (`__cpp_lib_modules`) is unsound, and `--stdlib=libstdc++` makes it newly reachable.
   - questions.md marks it "open, for the owner"; the state log shows no push or ask. Ask now, as 2126 and 2129 were asked.
   - The commit need not wait for the answer: record 0083 item 7 states the class and the default run is unchanged. The fail-closed default is (a), fixed in session 2.
3. **Should fix, with 2137.** 2130 was put to the owner as `NULL` and `size_t` only. It is wider: edg-backend-B's Q2, and my probe agrees.
   - `#define _GLIBCXX_STDLIB_H` then `<stdlib.h>` gives cerastes `malloc`, `free`, `abort`, `abs`, `labs`, `NULL` and `size_t`, and the compilers nothing.
   - Correct the question and record item 4 (c), and tell the owner.
4. **Should fix, in the notes.** test-mutator's item 2 holds work for Commit 3, not just a note. In particular, Linux CI loses libc++ at the switch and nothing turns red. Put `libcxx` in `ci_profile.part_names` on Commit 3's list, with walker_oracle and check_doc_examples for the renamed goldens.
5. **Note.** Audit T1's F2 (`-I/usr/include/c++/15 --stdlib=libstdc++-16` verifies) opens with this commit. 2129's refusal should catch it, because the two files differ. Add that program to 2129's tests; do not leave it to item 5.
6. **Note.** selftest.cpp ("the default row is libc++") and two ci-linux.sh asserts pin today's default. They flip in Commit 3 and are not in §1's list of self-test rows, so name them now or they are a stop.
7. **Note.** No page for `--stdlib=` yet. That fits invariant 8 (same milestone; Commit 3). The commit message carries no Claude trailer.

**Deferrals:** F4, F5 and edg-backend-A's item 2 are rightly deferred. For item 2, the fail-closed reading is that bootstrap stops when Linux has no `libstdc++` row, and never falls back silently to libc++. That is rule text for session 2.
**test-mutator's four choices:** accept all. They fail closed or have no soundness content.

## B. The forwarder: "fails closed" with option 5; the decision is yours, then Audit P's

**Text I propose** (the filed body unchanged, wrapped):
```
#ifdef _GLIBCXX_CSTDLIB
#include_next <cstdlib>
#else
#include_next <cstdlib>
#if defined(_GLIBCXX_CSTDLIB) && _GLIBCXX_HOSTED
<the filed lines from #ifndef VLIBC_CSTDLIB to its #endif>
#endif
#endif
```
**Why it closes the class.** libstdc++ defines its guard only when it reads its own text. In the hosted branch that text has just read the platform's `<stdlib.h>`, so the shim's second read of it is empty. The test is the event itself, not a name the program can supply. Under libc++ the forwarder adds nothing, because libc++'s `<cstdlib>` already includes `<stdlib.h>` and so reaches the shim.

**Measured** with the front end against g++ and clang, over libstdc++ 16, 15 and libc++ 21: 33 include forms, 12 pre-definitions, 1,287 rows an option (S/counsel/probe.py, out.txt, out5v.txt).

| Option | Rows that differ | What remains |
|---|---|---|
| filed | 45 | the hole you describe |
| 1 | 39 (20 are an artefact: my copy dropped the inner `#ifdef`) | 15 with guard + `#define EXIT_FAILURE 1`: `RAND_MAX`, `NULL`, `malloc` and more seen only by cerastes; through `<string>` and `<algorithm>` too under libc++ |
| 3 | 45, and 17 more forms refused | guard alone: `NULL`, `size_t`, `malloc`, `free`, `abs` |
| 5 | 4 | only `_GLIBCXX_STDLIB_H` + `<stdlib.h>`, which is 2130's class and not the forwarder's |

- **Your cases under option 5:** `<cstdlib>` then `<stdlib.h>`, the reverse, and `<string>` alone (all three libraries) are equal and have the contracts. `_GLIBCXX_CSTDLIB`, `_LIBCPP_CSTDLIB`, `VLIBC_CSTDLIB` and the pass-through macro predefined are equal. `<cmath>` alone has no contract, as the record states.
- **edg-backend-B's "no difference left" for option 1** holds only because his pre-definitions never combine the guard with `EXIT_FAILURE`.
- **Option 2** has option 1's fault with more names. I did not run it.
- **Option 3** does not remove the class, and it needs more in vlibc than 2116 and 2123 allow: a stop, the owner's.
- **Option 4** was open to the owner at 2121; he chose the forwarder. Also his.
- **Option 5** stays within 2123: the same macro around the same include, on fewer occasions. Log it as a new question that amends 2131.
- `_GLIBCXX_HOSTED` is a second net: the front end already refuses that program (error 337).

**Owed with it:**
- Change `FORWARDER_DIRECTIVES`, record item 4 (a) and vlibc's own check.
- Must-fail tests: each library's guard predefined; the guard with `EXIT_FAILURE`; the guard after `<cmath>`.
- `shim_fingerprint.py` must take pre-definitions in pairs.
- Read libstdc++ 14's `<cstdlib>` in the container for the same guard and hosted branch.
- Give Audit P this table and ask for a route where the guard becomes defined without a read.

## Checked
- The candidate's `src/` equals the audited snapshot (a2e14581a4). No existing `expect:` line or golden changes; the only new ones are the two new tests'.
- Proof recomputed: 6,726 refusal texts equal after path normalization. The other 32 equal their rerun apart from paths and a trailing blank line. The 25 tests' files (50) are equal apart from paths.
- Read in the logs: format, 15,564 headers, the new pair 8/0, driver self-test 1,522.
- From the reports, not rerun: test-mutator's mutants and second pass, Audit T1's programs, the byte-identical EDG command. The 37,378 count is from result.txt; it includes MANIFEST and the lock file, which differ, so 37,376 files are identical.
- I ran compilers and `cerastes-fe` only, no prover. My probe reads names and macros, so option 5 still needs hole_cxx.cpp and hole_std.cpp run with the prover.

## Needs
- The self-test pool's result, or the logged deviation.
- libstdc++ 14's `<cstdlib>`, lines 40 to 80, from the container.

