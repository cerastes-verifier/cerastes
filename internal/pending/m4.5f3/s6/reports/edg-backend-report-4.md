# edg-backend report 4 (M4.5f3 session 6: the conversion rows, the audit's should-fix 1 and note 6, the getter probe)

Written 2026-12-15 about 13:45 UTC. Nothing of mine is running. Nothing committed. Time: about 30 minutes.

**Outcome: DONE. No STOP.** Changed files (mine): `src/backend/encode.cpp`, `internal/encoding.md` (the bullet rewritten for the final rule). Full working-tree diff of both: `build/m4.5f3/s6/edg-backend/final4.diff` (the whole of `git diff -- src internal/encoding.md` since HEAD 26c2991c, so it includes the q1w work); the encode.cpp part alone: `encode-vs-HEAD.diff` (165 changed lines). `git diff --stat` also shows other agents' files (doc, record 0074, notes, `lemma_ensures_at_end.c`): not mine.

## Binary [R]
`build/cerastes` was linked at 08:35:22 (NYC), after the last write of `encode.cpp` (08:35:04); `frozen/q1x` is a copy of it (`sha256sum` of `build/cerastes` and `build/cerastes-fe` equals `frozen/q1x/SHA256`). `scripts/format.sh --check`: 124 files conform.
- cerastes `9eef369fd458060fffe84fa3caf0a91d9ce5ff3a703d28b8e7d6cfea4d165f98`
- cerastes-fe `4ca674f2f7627558a0c85a21efe9c609ec34daf6af4a002a257a3d747a0da9e4`
- cerastes-vir-selftest `c69ccce5c9e2956710f5a307d1b71707d79f5b4dcf1da94fc17e2e98fda0766b` (unchanged)
- cerastes-fe.sh `8d3bf80464f6612196a560b004ab596f45f036899f8127aef6e965294bd7bad3`

## What changed in the code [R]
1. **Conversion rows** (the extension): `seq_length` builds `SeqLen` at `seq_row_loc(e, {s})` (its `conversion` row, item 6, when the length is not in an exact position); `conversion()` (every cast node, in the one place where `b_.convert` is given its `SrcLoc`) takes `conversion_loc(e, ops[0])`, which applies the same rule when the operand, under casts, is `seq_macro_value` (the indirection of `cerastes_seq_at_`'s result, or a call of `cerastes_seq_len_`: positive identification by the header's routines). Any other cast keeps `loc_of(e->position)`.
2. **Should-fix 1** (user macro bodies, other files): `written_position` is now used only through `written_in_extent`: the original position is in no system file AND lies in the lemma's extent. The extent (`lemma_extent(cx_.routine)`, cached per routine): the `ghost` attribute's position (`is_spec_only_attribute` on the routine's attribute list: the `CERASTES_LEMMA(` invocation) to the body's `final_position` (the closing brace, as written, the same position the lemma's `end` loc uses), both through `diag_position`, same display file, ordered by (seq, col); unknown or inconsistent ends: no anchor accepted. `written_anchor` no longer stops at a rejected node: it recurses into its operands. The node's own position is kept only when `written_in_extent` (case (1)). The order for a row in a lemma: (1) own position if written inside the lemma, (2) first operand token written inside the lemma, (3) in a contract the clause's expression (`Ctx::clause_at`) if written inside the lemma, (4) the node's own position (a sequence-macro node: the lemma's first line). A token that is not inside the lemma cannot be an anchor, so a row can no longer name a line outside the lemma.
3. **Note 6**: the `Ctx::clause_at` comment now says it is set for every function's clause (the clause's `arg->position` when the routine is a lemma, else the attribute's) and read only by `seq_row_loc` in a lemma; written as a one-line comment above the field (no formatter split). The comment above `seq_row_loc` states the four-step rule and the extent.

## Probes before and after (audit's programs, c23, map rows of category out-of-bounds/conversion `file:line:col`; base = frozen/base, q1w = frozen/q1w, q1x = final) [R]
| program | base | q1w | q1x |
|---|---|---|---|
| b1.c (`#define AT_S0 cerastes_seq_at(s, 0)` on L4, used in a lemma body at L9; lemma starts L6) | b1.c:6:1 (+ ordinary L15:3) | **b1.c:4:31** (the `#define` line) | b1.c:6:1 (+ L15:3) |
| b2.c (`CERASTES_REQUIRES(cerastes_seq_at(HDR_S, 0) <= INT_MAX)`, `HDR_S` in b2.h) | b2.c:6:1 | **b2.h:1:15** | **b2.c:7:49** (case (3): the clause's `<=`; the `0` is a literal) |
| c1.c (`#define COND (cerastes_seq_at(cerastes_seq_empty(int), 0) <= 3)` in `REQUIRES(COND)`; a `decreases` over `empty`; lemma `m` with `decreases len(drop(s,1))`) | 6:1, 6:1, 13:1 | **4:59**, 6:1, 15:59 | 6:1, 6:1, 15:59 |
| c2.c (`REQUIRES(cerastes_seq_at(cerastes_seq_empty(int), 0))`, the whole clause is the operation) | 5:1 | 5:1 | 5:1 |
Files: `build/m4.5f3/s6/edg-backend/probe/aq/*.{base,q1w,cur}.vpr.map`. b1 and c1's first row return to the lemma's first line (their base), b2's lands in the clause of the lemma itself.

## Proof [R] (outputs `build/m4.5f3/s6/q1x/`, logs `build/m4.5f3/s6/edg-backend/q1x-*`)
| Check | Result |
|---|---|
| `regen_vpr.py -j 6` against base: written | 10605 (expected 10623: **18 missing = the c++20 files of `tests/annotations/seq_*_class.cpp`, `seq_*_class.cpp` negatives and `tests/memory/*pred_seq_class*.cpp`**, tests another agent added to the working tree for Part X, which the front end refuses today; none of them exists in base or in q1w's tree; they are Part X's reader's, not a result of this change) |
| `vprdiff.py base/vpr q1x/vpr` | 10557 identical, **36 differ, all `.vpr.map`, the same 18 tests as q1w** (list in report 3); 12 only in new (tests added since base, as in report 3); no `.vpr` differs |
| `vprdiff.py q1w/vpr q1x/vpr` | **10605 entries in both, 10605 identical, 0 differences**: no existing test (and no new test of the working tree) has a row of the new kinds off the lemma's first line, so no newly moved test beyond q1w's 18 |
| selftest | 4441 lowering cases, 1162 rejection cases, 0 problems; directory identical to base's |
| `rejections.txt` | identical to q1w's (3910 runs, 5988 lines; differs from base only by the two lines of `lemma_reject_call_malloc_bare.c`) |
| `rejtexts` | 3910 files identical to q1w's apart from the command line |
| probes after the change | `p4.c` (contract and body: `len - 1`, `of(unsigned char, n)`, `at(..) + len`, `of(.., 300)`, `concat`, a local): every sequence row at the user's line (e.g. the length's conversion at 14:37, 17:86, 9:39, 12:59; the `at`-element's conversion to `unsigned long` at 17:57); none left at the lemma line; the ordinary function's rows unchanged (25:3). `lchk_back_a.c`: conversion at 9:54 (was 6). `p1.c`, `p3.c` unchanged from report 2/3 |
Not run: run_tests.py, Silicon on the suite, mutation lane, check.sh.

## (3) A getter's `cerastes_unfolding` value under a lemma [R]
Probe `probe/p5.c`: a lemma `ensures nodes(n) && cerastes_seq_len(node_values(n)) <= 5` over a getter `node_values` returning `cerastes_seq(unsigned char)` with `cerastes_seq_of(unsigned char, n->value)` (a failing `conversion` row). The row stands at the GETTER'S OWN line (16:139, the `n->value` token in the getter's definition), identically in base, q1w, q1x (the map files are byte-identical): `unfolding_body` encodes it with `cx_.fn = &scratch` (not a lemma), the getter's tokens are not inside any lemma, so the row names the getter's definition, where the operation is written; the lemma's line is never involved. Not a limit; no change. (A getter's value allows only the forms `concat(of(..), getter(p->next))` and so on; a `_at`/`_drop` in a getter's value is refused today with `unsupported_annotation` at `node_values(n)`: a program in `p5.c`'s first version.)

## (4) Where each row kind is reported inside a lemma now [R/I as marked]
Rule: (1) the node's own position if the user wrote it inside the lemma, (2) the first operand token written inside the lemma, (3) in a contract the clause expression's position if written inside the lemma, (4) the lemma's first line (the `CERASTES_LEMMA(` line, col 1).
- **`out-of-bounds` of `_at`, `_take`, `_drop`**, **the length's `conversion`** (non-exact position, item 6) and **the front end's `conversion` around either value** (e.g. the element of `_at` widened in `at(..) + len(s)`): same rule for all three kinds. A body statement or a clause with a written operand token (`s`, `n`, a variable, a non-folded expression: `n + 1`, `1 + 1`): at that token's line (and column). [R: p1, p2, p3, p4]
- **`_of`'s element `conversion`**: at the element operand's own position, written even for a literal (`of(unsigned char, n, 300)` rows at 11:69 and 11:72); never moved; not given the rule. [R: p4]
- **Operands all macro-made, in a BODY** (`CHECK(cerastes_seq_at(cerastes_seq_empty(int), 0) <= 3)`, a literal index/count with only `cerastes_seq_empty`/`of` operands): no written anchor and no clause: the lemma's first line (listed). [I from p3's contract case and the code; the body shape has no probe or existing test]
- **Operands all macro-made, in a CLAUSE**: the clause expression's position: `<=` of `cerastes_seq_at(cerastes_seq_empty(int), 0) <= INT_MAX` is at its own line (p3: lines 7 to 10, p2 row 74 at 13:12). **When the clause expression is itself the operation** (c2.c) or the clause comes from a user macro (c1.c `COND`): the lemma's first line (5:1, 6:1). [R]
- **`decreases` over macro-made operands** (c1.c second row, `len(drop(empty, 0))`): no clause position is set for a measure (`encode_measure` takes the `continue` before it): the lemma's first line (6:1). A measure with a written operand (`len(drop(s, 1))`): at the operand (15:59). [R]
- **An operand that is a token of a user macro's body** (b1.c, c1.c) or of another file (b2): never an anchor; the row falls to (3) in a clause (b2: the `<=`), else to the lemma's first line (b1 back to 6:1). The ordinary function's row of the same macro is unchanged (b1 L15). [R]
- **A getter's value** under a lemma: its own definition's line (above).
- **An ordinary function** (contract, body, ghost statement, `check`, a `pure` function's body): unchanged, at the statement's or clause's own line.

## Test lines for a new pin [R]
- **A conversion row in a lemma BODY** (verified by Silicon with q1x, c23; base reports line 4): file `probe/pin_body.c`:
  ```
  CERASTES_LEMMA(void body_len(cerastes_seq(int) s)     // L4
      CERASTES_REQUIRES(1 == 1)
  {
      size_t k = cerastes_seq_len(s);                    // L7  <- here
      CERASTES_CHECK(k == cerastes_seq_len(s));
  })
  ```
  `build/cerastes verify` (q1x): `pin_body.c:7: error: conversion: in cerastes_seq_len(...): the length of the sequence may not fit in unsigned long` (one error); base: `:4`. expect line: `// expect: error conversion @ L<the line of the declaration>` (7 here; in the test it is the file line of `size_t k = ...`). Twin: the same lemma with `CERASTES_REQUIRES(cerastes_seq_len(s) <= 1000)` should verify [I, not run].
- **A conversion row in a lemma CONTRACT**: I found no shape where it fails visibly: `ENSURES((unsigned long long)cerastes_seq_len(s) <= 5U || 1 == 1)` and the same over `cerastes_seq_len(cerastes_seq_concat(s, s))` both VERIFY (q1x and base, Silicon run), so the contract's conversion row is proved or assumed there; the position change is visible in the map (the rows move to the clause line: p4 rows 9 to 12), not in an error. A pin for the contract must be a map-level check or must wait for a shape that fails; I did not search further.
- Out-of-bounds pins for `requires`/`ensures` already exist (the test-mutator's `lemma_seq_row_line_*`, `lemma_ensures_at_end.c`).
