# Re-read of Audit P's fixes, p2 -> p4 (Opus, read only, 2026-12-29)

**Verdict: PASS. Nothing blocking, nothing to fix before Commit 4; three notes.** No wrong program verified. The delta adds no inhale, assume, row or message. Lines: S/p4-wt/src/vir/lower.cpp (blob c97d2a31e6 = W's).

1. **Can it make a wrong program verify? No (by reading, then tested).**
   - `loop_keeps_first` (31765) is monotone. Old `reads >= 2` implies `atoms >= 2` (31804: the same test without `read &&`). An old `ReadsRange` hit is still a hit: `site_cells` returns nothing for a range site (13614, 14670), so `cell_chunks` is 0. `heap_part`, `chunks`, clause (a) are the same values; `two_blocks` and `many_steps` are only or-ed in. True gives the base's text at both callers (31833 `continue`; 35935 `perm(first)`).
   - `uneven` is the same truth value: `count_if > 0` for `any_of` over the same list, both early exits 0/false. Readers 9078 (copies) and 23194 (calls) unchanged.
   - Order: `Fn {}` (40538), then nkeeping, uneven, nloops (40551 to 40553), before any row. Only reader of the two counters: 31818, reached only where `uneven` holds. No body, dispatcher, pure function, program_start (`Fn {}` at 42680, 43229): 0/false as before. Lemmas, constructors, `main` take the one path at 40551, as on p2.
   - New mix, outer loop admitted and inner loop kept (two blocks only inside): the correct program verifies on p4 (base: false `permission`), both checks of its false twin are reported; with the keep on a `char` base, p2 and p4 give the same errors.
2. **Does the code say (a) to (e)? Yes.** Two places count wider than the words, both towards the base's text: (c) "another block" is "another `hb` term", so two pointers to one block count as two; (e) a call inside a compound store's shared address is listed twice by `calls_in_stmt`.
3. **Null and overflow.** `first_part` is set before its use and points into a const vector; `same_expr` takes null (269 to 278). `nkeeping * nloops * chunks` (31818) is an `int` product computed before the `||`: over 2^31 it is undefined behaviour in the tool; a wrapped value could only admit the place (time, not soundness).

**Notes** (none needs a new audit): N1 the product in `long long` (31818). N2 the comment at 31803 ("with `read &&` before the test it counts the read atoms alone") describes code that is not there; drop it. N3 the time bound of (e) is not re-measured by me beyond the program below.

**Reproduced:** p4 writes the base's Viper byte for byte for Audit P's S1, S2, S3 programs (t1h_keep, t2_heap2_keep, o1_bad; 3 to 6 s, one error each, as base). My own comparison of S/base/vpr and S/p4reg/vpr: 19,579 of 19,587 the same, 8 differ (the 4 known tests x 2), none gone, 28 new; no refusal line gone, 23 new (two owed tests). Self-test p2 to p4: every old case identical, only `looplst_*` new, one `_today` case for each new clause; log 6201 + 2005, 0 problems.
**Not reproduced (taken from the logs or the state file):** the 8 restored by unkr.py, the 200 test runs, the smoke sweep; the self-test binary not run again.
Probes: /tmp/claude-1000/s/039938508984/scratchpad/rr (m_*.c, k_*.c, run.sh). Nothing of mine is running.
