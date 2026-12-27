# Re-read R1: `src` from e97f5cda04 (c1a) to 6e99617602 (c1b), 16:16Z to 16:24Z

**Verdict: nothing blocking, but Audit G's finding 1 is not closed.** I found no program that c1a refused and c1b passes. Audit G's program 1, with its own 4 s swap, still ends in `verified` on c1b.
[R] = run or read here, [I] = inferred. `A` = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/p1/auditor-r1`. "Passes" means the run reached Silicon (cut off by `silicon_timeout`), unless I say `verified`.

## Blocking
None.

## Should fix
1. **The gate now compares with the scan's text, but the scan is itself a late read** (`src/backend/annotation_checks.cpp:2757`, `src/driver/pragma_gate.cpp:180`).
   - **Timing** [R, `strace` on `auditor-g/sw/m.cpp`, c1b]: the front end opens `s.h` at 0.01 s. The back end's first open is at 9.1 s, the listing runs' at 13.0 s. The fix closes only the last gap.
   - **Swap of `#if 1` for `#if 0`** [R], written in place or renamed over, on runs of about 12 s:

   | Swap at | c1a | c1b |
   |---|---|---|
   | 1, 4, 8, 9.3, 9.8 s | passes | **passes** |
   | 10.3, 10.8 s | passes | refused |

   - **To the end** [R]: c1b, swap at 4 s, no hook: `verified (3 functions; ...)`, exit 0. The verifying run had read `#pragma GCC ivdep` live.
   - **Variant** [R]: if the new text has no pragma at all (swap at 4 s), the scan records nothing, the gate never runs, and c1b passes.
   - It still needs a write during the run, and c1a had the same hole, hence not blocking.
   - **Texts that claim too much:** record 0017 line 231 ("a file that changed since included (Audit G)"), line 232 ("no wider"), and the comment at `src/backend/verify_config.h:15`. The window is most of the run; the comparison of question 1020 starts its readings within about 10 ms of the front end.
   - **Possible fix** [I, not built or timed]: give the first two readings `--list` from the start and judge against those listings. The 4 s swap would then differ in text and be refused. The variant also needs every own file's scanned text compared, not only files with a record.
   - **Otherwise:** correct the three texts and list this window as open in `soundness.adoc`. Line 127 names "a file changed between the two reads" only for the preprocessor scan.

## Notes
2. **The rest of the gate holds by reading** [R]. An entry without text is refused. Every entry is judged, and the first one not skipped always gives an error, so removing duplicates cannot empty the list. A name that does not resolve is refused. `UnlistedPragma` is built in one place outside the self-test, always with its text.
3. **`listing_failure` cannot end in `verified`** [R].
   - Skipped pragma: exit 3 with the listing error. Live pragma: exit 3.
   - No pragma, so no listing runs: Silicon verifies, and the run ends with exit 3, "was active and the program still verified".
   - `listing_failure=0` and a misspelt name are refused, exit 2.
4. **Signature hook** [R]: only `--cerastes_checks_selftest` sets it, and `cerastes verify` refuses that option. It fires only when the same annotation has no substitution error yet, so its test needs an annotated function before it. With one, c1b gives one more error than c1a, at the lambda's function; without the option both exit 0.
5. **Attribute tag** [R]: 348 programs on both builds, no verdict differs. 62 dropped `gnu::` and `clang::` attributes move from `unrecognized_attribute` to `unsupported_attribute`. By reading, `report_attribute_event` reports with either tag.
6. **Item 5's text** [R]: the `#include` now reads "a header that this `#include` reaches holds a diagnostic pragma". By reading, every site is still reported, placed or not.
7. **Guards** [R]: each of the four macros is defined as 1 in one header at `9a224d16f2` and is absent at `c8a18a5c47`. I read the four errors in `edg-backend-h/guards-oldpin.txt` and did not recompile.
8. The `src` diff adds no inhale, assume or axiom [R].
9. Not mine and still running at 16:23Z: pid 852836, `frozen/c1a/cerastes verify audit-pa__internal_CC_2719.c ... list_events`, 7 minutes at that point. I left it alone.

## What I ran [R]
- **File shapes, c1a against c1b** (`A/matrix.py`, `A/matrix.txt`): 98 programs, C23 and C++20: BOM, CR LF, both, no final newline, a splice, trailing blanks, two directories with one header name, and a file read twice (same name, symlink, hard link, `..`, copy) in the orders live/skipped. The two builds agree on all 98. No live pragma passes and no skipped one is refused, except 8 with `#line`, which both refuse earlier for that reason.
- **Swaps:** `A/swap.py`, `A/swap2.py`, `A/end.py`. **Attributes:** `A/at.txt`, `A/at2.py`. `cerastes --selftest` on c1b: 1291 checks pass.
- The `src` of `W` equals the snapshot. That c1b was built from it I take from its README.

## Not run
The test suite, `run_selftests.py`, the `.vpr` comparison, a change in another file (a macro's value), a file changed between two inclusions, macOS. I read the test for `listing_failure` in `W` and did not run it.

All processes I started have ended. My scratch (21 MB) is kept under `A`.

