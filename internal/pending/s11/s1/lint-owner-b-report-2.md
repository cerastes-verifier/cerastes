# lint-owner-b report 2 (S11 session 1): the 21 T-L Silicon runs, 2026-12-22 01:30Z

**None of the 21 mutants verifies its must-fail twin** [R] (`lint-owner-b/run_list.log`, `runs/*.slog`, `runs/verdicts.txt`; one
run at a time). The 3 unmutated twins (c++20) each give their one expected error.

**Correction of report 1 section 4 (Audit LA S3):** "predicted for all 21: not verified, the twin's error stays, possibly with
others" holds as "not verified" for all 21, but not "the error stays" for 06.

| runs | predicted | observed |
|---|---|---|
| 01-05, 13-15: drop-tk, flip-tk (assert, ending-row; drop-tk invariant), out-of-guard | twin's `check @ L31` stays | exactly `check @ L31` |
| 06: flip-tk invariant | `check @ L31` stays | **the check is gone**: one `internal @ L25` (the invariant at vpr 138: "Contract might not be well-formed ... insufficient permission to access v_r__2.d_int"). The twin would fail |
| 07, 10, 11, 16, 19: array_and_member_wrong | `check @ L37` stays | exactly `check @ L37` |
| 12: other-tk invariant | `check @ L37` stays | `check @ L37` and one `internal @ L29` (invariant on entry, permission to `loc(block_of(v_p__1), k).v_int`) |
| 08, 09, 17, 18, 20, 21: written_site_wrong | `check @ L34` stays | exactly `check @ L34` |

By record 0067 item 9, 19 of the 21 are survivors of these twins (same errors as unmutated): the twins do not exercise those
guards. T-L row 2: an `invariant` mutant is re-proved at entry and back edge; an `assert` or ending row only checks what the
invariant's preservation checks too [I]. No rule.

Read-chain classes: **their claim in report 1 ("all refused") is about the token ghost dropped or flipped inside a condition. No
class removed or swapped an ARM; Audit LA's B1 is exactly that** (step 1, report 3).

Extra, running: the `invariant`-line drop-tk, flip-tk, out-of-guard mutants on the two twins that hold no block token
(callee_wrong, invariant_about_zero), which the 21 lacked; outcome in report 3.
