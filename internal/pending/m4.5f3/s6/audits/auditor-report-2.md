# Auditor report 2 (M4.5f3 session 6, Audit Q1 re-read: the extent rule and the conversion rows)

Written 2026-12-15 about 08:49 New York time (started 08:42). Read: `git diff c4649184 -- src/backend/encode.cpp` in the session worktree (the only file under src/ that differs), edg-backend report 4.
Binaries: frozen/q1x (cerastes sha256 9eef369f..., equal to the session worktree's build/cerastes, linked 08:35:22 after encode.cpp's last write 08:35:04) against frozen/base and frozen/q1w. Not rebuilt by me.
Probes and outputs: build/m4.5f3/s6/audit-q1/r2/ (sources, `c23/` and `c++20/` with `.base/.q1w/.q1x` `.vpr`, `.vpr.map`, `.out`; `real.*.out` and `pin.*.out` are runs with Silicon). Nothing of mine is running. Nothing edited or committed.
[R] = reproduced by me, [I] = inferred from reading.

## Verdict
**No blocking finding.** Should-fix 1 of report 1 is closed on every program that showed it. The extension changes positions only. **One should-fix (a missing pin for `conversion_loc`), the rest are notes.**

## (1) Should-fix 1: closed, with one contrived hole
- [R] Rows that q1w put on a `#define` line or in a header are back inside the lemma under q1x (c23 and c++20 alike):
  | program | q1w | q1x |
  |---|---|---|
  | b1.c (body, `AT_S0`) | b1.c:4:31 | b1.c:6:1 (lemma's first line) |
  | b2.c (clause, `HDR_S` from b2.h) | b2.h:1:15 | b2.c:7:49 (the clause's `<=`) |
  | a1.c rows 74, 75 (clauses) | 5:31, 6:15 | 12:29, 13:49 (each clause's `<=`) |
  | a2.c row 65 (body) | 5:31 | 14:1 |
  | a4.c (body / clauses, header macros) | a4.h:1:35, a4.h:2:15 | a4.c:18:1 / a4.c:20:33, 21:49 |
  | c1.c row 73 (`COND`) | 4:59 | 6:1 |
  With Silicon, q1x: `b1.c:6: error: out-of-bounds` for the lemma, `b1.c:15` for the ordinary function.
- [I] How the extent is computed (`encode.cpp`, `lemma_extent`, `written_in_extent`): first end = `diag_position` of the routine's `ghost` attribute (the outermost macro invocation that holds the lemma), last end = `diag_position` of the body block's `final_position` (the closing brace as written). It is used only when both ends are known, in one file and ordered; an anchor must have a non-system original position in that file between the two ends by (seq, col). `lemma_extent(nullptr)` gives no extent. Every failure path refuses the anchor, so the row falls to the clause or to the node's own position.
- [R] The shapes you named (audit-q1/r2):
  - **Lemma at the end of a file, no trailing newline, operation on the last line** (e1.c): 7:34, right.
  - **Lemma in an included user header** (e2.c, e2.h): the header lemma's rows at e2.h:4:34 and e2.h:2:39, the main file's at e2.c:9:34. Each in its own lemma.
  - **Two lemmas on one line** (e3.c): 5:103 for the first, 5:241 and 5:196 for the second; the column ranges do not mix.
  - **Closing brace from a macro** (e4.c, `#define RB }`): the extent is inconsistent (the brace's position is the `#define`, before the lemma), so no anchor: both rows at 7:1. Fail closed, but q1w had these two rows right (10:34, 8:39). Opening brace from a macro: unaffected (16:34, 14:39).
  - **Whole lemma in a user macro's body** (e4.c `WHOLE`): 20:1, the line of the use (q1w: the `#define` line 19).
  - **Lemma inside an outer user macro** (e4.c `WRAP(CERASTES_LEMMA(...))`): 26:34, 24:39, right.
- **note. One shape still accepts a token outside the lemma.** [R] e7.c: `WRAP(` on line 6, `#define AT_T0 cerastes_seq_at(t, 0)` on line 7 inside its arguments, then two lemmas; the second lemma's `CERASTES_CHECK(AT_T0 <= INT_MAX)` is reported at 7:31, before both lemmas. Cause: the first end is the outermost invocation, not the lemma's own `CERASTES_LEMMA(`. It needs a directive inside macro arguments, which is undefined behaviour in C and C++; the front end accepted it without a message here. e5.c (the `#define` inside the lemma's own parentheses) is reported at that line, 8:31, which is inside the lemma.

## (2) The extension: positions only
- [R] 16 programs in c23 and c++20 plus e7.c in c23 (a1..a4, b1, b2, c1, c2, d1, `orch/lchk_back_a.c`, e1..e7), base vs q1w vs q1x: every `.vpr` byte-identical across the three, stdout identical, row counts equal. Script over every map row that differs between any two (142 rows in the 32 runs I scripted): same Viper line, same failure kind, same text, category `out-of-bounds` or `conversion`; only file, line and column differ. 0 bad.
- [R] With Silicon:
  - `lchk_back_a.c`: base `:6 conversion` and `:9 overflow`; q1x `:9 conversion` and `:9 overflow`. Same two errors, same exit status.
  - e6.c (lengths, casts, a user-macro cast, an ordinary function): 9 errors and 1 note with the same texts under base and q1x, exit 1 both; four lines moved from 8 to 9, 11, 19, 20.
  - `lemma_ensures_at_end.c` line 13, `lemma_seq_row_line_check.c` 14, `_local.c` 14, `_requires.c` 12: unchanged from q1w.
- [R] Ordinary functions unchanged across the three: a3.c, e6.c's `ord` (rows at 30:3, 31:3, 33:3, 4:20), b1.c line 15.
- [I] By reading: in `conversion()` the new `l` is only the location of the `to_bool`, `bool_to_int` and `convert` nodes; no rejection in that function uses it. `seq_macro_value` and what it calls (`seq_call_kind`, `seq_routine_of`, `seq_at_call`, `operands_of`) only read the IL, so running them on every cast of every program has no effect. Outside a lemma `seq_row_loc` returns `loc_of(e->position)`. The length node's location is read at `src/vir/lower.cpp:16107-16117` (the row and an internal error) and nowhere else.
- **note.** A user's own cast in a user macro around a sequence value (e6.c, `#define AS_INT(x) ((int)(x))` on line 4): its `conversion` row moves from the `#define` (4:20 in base and q1w) to the operand in the lemma (12:46, 18:7). Where the operand has no token in the lemma (`int y = AS_INT(LEN_S);` in a body) it stays at 4:20, as in base. So report 4's "a row can no longer name a line outside the lemma" is true of the sequence macros' own nodes, not of this cast; that is the old behaviour, not a regression. `internal/encoding.md:2289-2290` ("(4) the node's own position, the lemma's first line") has the same imprecision.
- **note.** `seq_macro_value` looks through every `eok_cast`, explicit ones too; its comment says "implicit conversions". Position only.

## (3) Anything else in the delta
- [R] Nothing else: the `Ctx::clause_at` comment (note 6 of report 1, done), the cache `lemma_extents_`, and the hunks above.
- [I] The gate is `cx_.fn->lemma`, the extent comes from `cx_.routine`. Where the two would not be the same lemma the extent test refuses the anchor.

## Tests (outside the brief, checked because they appeared in the tree)
- [R] Seven new negative pins pass with q1x in the one mode I ran each: `lemma_seq_row_line_bodylen.c` (conversion, L14), `_bodylimit.c` (L11), `_callarg.c` (L19), `_clausefallback.c` (L12), `_macrooperand.c` (L13), `_ordmulti.c` (L14), `_take.c` (L14). `_bodylen.c` and `_macrooperand.c` fail on q1w (line 11 for each), so they pin this delta. These close most of should-fix 5 of report 1. The `_ok` twins and the other mode of each were not run.
- **should fix. `conversion_loc` has no pin.** `_bodylen.c` goes through `seq_length`, not through `conversion()`. Report 4 says it found no contract shape that fails visibly; one exists. [R] e6.c line 11, `CERASTES_ENSURES(cerastes_seq_at(s, 0) + cerastes_seq_len(s) <= 100)`: q1x reports `e6.c:11: error: conversion: the value may not fit in unsigned long`, base reports it at line 8 (map row 144: 8:1 -> 11:38).
- **note.** Not pinned either: the clause side of the extent rule (b2.c: a macro operand in a `requires` goes to the clause's line) and the fail-closed shape (closing brace from a macro).

## Not determined
- The 10605-file regeneration, `rejections.py`, `rejtexts.py` and the self-test for q1x: not re-run. Report 4's figures (q1x identical to q1w on all 10605) are consistent with what I saw; they also mean no test that existed then separates q1x from q1w.
- Whether frozen/q1x was built from the current encode.cpp: the times and the sha256 agree; a rebuild would settle it.
- Whether the front end diagnoses a directive inside macro arguments under other options (e5.c, e7.c ran clean here).
- The page and record wording (should-fix 4 of report 1): not re-read, apart from `internal/encoding.md:2284-2294`, which now lists the rows that stay at the first line.
