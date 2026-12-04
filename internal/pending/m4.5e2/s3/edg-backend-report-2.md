# edg-backend report 2 (Task 2) — M4.5e2 session 3, 2026-12-03, 20:57 to 21:10 UTC

Part C's encoder half taken up on this session's base. Only src/backend/encode.cpp changed in the worktree (by me); the gate
kPointerArithmeticAnnotations stays {false}. Anything else listed by `git status` (src/vir/*) is another agent's.

## 1. The encoder half on this base
- Ran `git apply --check internal/pending/m4.5e2/s2/partC/encoder-half-e2-edg30.patch`: ok; applied. `git hash-object
  src/backend/encode.cpp` = 6b52c2c0a8973ba74f14679b6cf7b6296c14087a = `git rev-parse refs/tmp/e2-edg30:src/backend/encode.cpp` (equal).
  `git diff --stat`: encode.cpp, 847 insertions, 91 deletions.
- Local build (flock build/m4.5e2/build.lock cmake --build build/cmake): ok, 7 s.
- Snapshot refs/tmp/e2-edg40 (path-limited to encode.cpp; parent 7f022d16 = HEAD when I took it: the orchestrator's record
  0065 amendment landed after aeffe16c, so the snapshot's tree also holds that record; src/ outside encode.cpp is aeffe16c's).
  Shipped to lane edg, `build --fast` ok (21 s), `git status --short` empty, HEAD 092e1e5c.
- Proof, closed gate, lane edg, capped table, -j 4 (the table in force 20:58 to 21:02, `capped`):
  * `scripts/rejections.py build/e2s3-edg40/rej.txt --base build/e2s3-rejected-base.txt -j 4`: "identical to
    build/e2s3-rejected-base.txt" (2758 runs, 4221 lines; 49 s). The base record was made in lane base on the baseline binaries
    (aeffe16c): build/e2s3-rejected-base.txt (4221 lines; copied to lane edg's build/).
  * `scripts/regen_vpr.py --out build/e2s3-edg40/regen -j 4`: 7832 expected, 7832 written, 0 missing (139 s); then
    `scripts/vprdiff.py build/e2s3-base-regen build/e2s3-edg40/regen` (base-regen = a cp -r of the lane base's build/e2s3-base/regen):
    "compared 7832 entries (7832 in both): 7832 identical, 0 differences; 0 allowed, 0 unexpected" (rc 0).
  So the encoder half is neutral on THIS session's baseline (after Flips X), as the closed gate must be.
- Not run: the VIR self-test on e2-edg40 (no src/vir change in this snapshot), the soundness audit (the half is unaudited and off
  the branch), any test of tests/.
- Lane edg ends on the CLOSED e2-edg40 (rebuilt after the probes below), clean. Timings in this report: unknown box load (see report 1).

## 2. Question 510: a global array plus a CONSTANT in a check or a loop invariant
Method: the open tree = refs/tmp/e2-edg41o (e2-edg40 with `kPointerArithmeticAnnotations {true}`; encode.cpp blob equals the
blob of refs/tmp/e2-edg30o, aaaa7d6d17da), shipped to lane edg, built, single-file `build/cerastes verify <f> --std=c23` and
`--std=c++20` runs only. Probes: build/m4.5e2/edg/probe41 (v*, w*, x*) and probe41m (an 18-file matrix) locally; lane edg
build/e2s3-probe41, build/e2s3-probe41m. The matrix's output: build/m4.5e2/tmp/matrix41.log. `g` is `int g[8]`, `q` a local
`int *`, in a `check` and in a loop invariant (written `0 <= i && i <= 2 && <form>`). EXCL = the encoder's fall-through text "in
the count of `owning(n)` or in an expression the front end folded to a constant (`g + 1`, `&g[1]`...: write a variable offset;
M8...)", the one `pointer_arithmetic_refusal` makes when `annotation_position()` is false because `const_depth != 0`.
BUILT = the encoder built the node and the checker's (src/vir/check.cpp:4726) "the address `g + 1` of an array element in an
annotation is not accepted yet (record 0065 item 7: Part C)" is the first and only stop.

| form (check / invariant) | c23 | c++20 |
|---|---|---|
| `q == g + 1` alone, check | BUILT | BUILT |
| `q == g + 1` alone, invariant (x01) | BUILT | BUILT |
| `q == g + 1` as a LATER conjunct (`0 <= i && ... && q == g + 1`), check x03 and invariant v04, inv_val_add | **EXCL** | BUILT |
| `q == g + 1` as the FIRST conjunct (x02) | BUILT | BUILT |
| `q == g + n`, `q == g + 8` (one past), `q == p + 1` over a parameter, `q == a + 1` over a local array | BUILT | BUILT |
| `q == &g[1]` (check and invariant) | accepted, verifies (Subscript form: check.cpp takes it today; v02, w03) | same |
| `sum_to(g + 1, 3)` (check and invariant) | **EXCL** | **EXCL** |
| `sum_to(&g[1], 3)` | NOT the exclusion: the application rule's text "a pointer argument of sum_to, which reads through it, that is none of: ... `p + c`, `&p[c]` over one of those" | same |
| `sum_to(g + n, 3)` | BUILT | BUILT |
| `forall(nonneg, g + 1, 3)` | BUILT (not excluded) | BUILT |
| `forall(nonneg, &g[1], 3)` | the checker's old text "an element read under a quantifier whose pointer argument is not a pointer variable or a named local array (record 0061 item 3...)" | same |
| `g + 1 != NULL` (a whole integer constant folded from addresses) | EXCL (as intended: question 478) | its own `array_address_null_test` rule |
| contract (`requires(q == g + 1)`, `ensures(r, r == g + 1)`) | refused first by "other than a pointer parameter in a contract" (item 7's own rule), not the exclusion | same |

ANSWER (read in the encoder and run; the checker's side is predicted). Same source expression, several shapes: the plain VALUE
form `check(q == g + 1)` is refused by the exclusion only in some shapes, and which shape depends on the mode and on its place in a
`&&` chain; the premise that the value form, `forall(f, g + 1, 3)` and `sum_to(&g[1], 3)` all meet "the same exclusion" does not
hold form by form (`forall(f, g + 1, 3)` is BUILT; `sum_to(&g[1], 3)` is refused by the application rule, not by the exclusion,
though for the same root cause below).
What the exclusion is, shown by a debug build (refs/tmp/e2-edg42d, a `fprintf` in `pointer_arithmetic_refusal`'s fall-through,
NOT a candidate; lane edg ran it for x03, v04, inv_val_add and chk_app_add, then went back to e2-edg40): in every EXCL case the
refusal fires at `const_depth=1 addr_const=1 no_read=0 old_depth=0` (`pointer_argument=1` for the application, 0 for the value
forms): the bump comes from `address_constant` (the `ck_address` / `abk_variable` constant, which raises BOTH counters: line ~10669),
not from the integer-constant paths (lines ~895, ~9273, ~9769, which raise `const_depth` only and are the folded integer constants
over addresses that must stay refused). So the folded constant is an ADDRESS constant, `annotation_position()`'s `const_depth != 0`
refuses it, and `const_depth <= addr_const` is the code's own discriminator. This agrees with record 0065 item 7's paragraph on the
form ("the front end folds it to an address constant") and item 2 (an address constant is read from its original expression).
WHY the shape matters I did not read in the IL (briefing: single-file verify runs only): the front end hands an `enk_constant` for
`g + 1` in C23 as a later conjunct (`0 <= i && q == g + 1`, check x03, invariant v04 and inv_val_add) and as a call argument in both
modes, and a plain `padd` otherwise (alone or first, and everywhere in C++20 besides the call argument). OPEN for the il-analyst
to confirm in the IL: "same expression, two shapes by mode and by `&&` position".
Can the original-expression read be reused as it is? For the VALUE form, yes, as predicted from the code I read (not run):
 - One test changes, `annotation_position()`: take a flag `offset_only` and test `offset_only ? const_depth > addr_const :
   const_depth != 0`; `pointer_arithmetic_position(offset_only = true)` passes it. The same flag in the two refusal helpers
   (`annotation_position_refusal` ~2461, `annotation_arithmetic_refusal` ~2488: both begin `... || cx_.const_depth != 0`). `pdiff` and
   the orderings keep `const_depth == 0` (question 478). A folded integer constant over addresses (`g + 1 != NULL`, `&g[1] < &g[2]`)
   comes through `constant_value`'s integer path, which does not raise `addr_const`, and stays refused. About 6 lines.
 - The built node is `ElemAddr(GlobalAddr g, 1)`, as `g + n` already is (BUILT today, c23 and c++20). `address_constant` already compares
   the folded type (`x->type != t.t`).
 - Predicted, NOT read beyond check.cpp:4726: the checker's stop for it is the same one as for `g + n` (an `ElemAddr` with
   `elem_form != Subscript` outside a code position, check.cpp:4726); once the il-analyst's C2 accepts `g + n` on a named global base,
   the constant offset should pass by the same rule (its bound row would be constant). I did not read the bound-row code. A contract
   keeps refusing a global base by item 7's own rule ("other than a pointer parameter", question 491), so no contract is affected.
 - An APPLICATION or QUANTIFIER argument (`sum_to(g + 1, 3)`, and `sum_to(&g[1], 3)` which is refused by the application rule, not the
   exclusion) needs more than that one test: `offset_argument_form` returns 0 for a node that is not `enk_operation`, so a folded
   constant argument is never the "offset top"; and `cx_.argument_top` must be the ORIGINAL's top node while the constant is read, else
   `pointer_arithmetic_position(true, e == argument_top)` refuses `g + 1` as "below the argument's own top node" (line ~2451).
   Estimate (not built, not tried): about 10 more lines in `offset_argument_form` and `address_constant`. Changing `annotation_position()`
   alone does NOT lift these. The `&g[1]` case as an argument: I infer it is a folded constant too (the application rule's text, not the
   exclusion's, fires), not read in the IL.
 What blocks it: nothing in the encoder that I found. The risk: the C23 later-conjunct case (and the application argument) would flip
 from a rejection to a built form, and a plain `padd` and a folded constant must give the same VIR in each mode: the tests must pin
 each shape per mode (x03, v04, inv_val_add; chk_app_add).

## 3. State of the lanes at the end of Task 2
Lane edg on closed e2-edg40, clean, built. Lane work/lint/il/base on aeffe16c, clean. Audit: not shipped. Probe leftovers: lane
edg build/e2s3-probe41, build/e2s3-probe41m, build/e2s3-edg40/, build/e2s3-base-regen (copy of the baseline's regen, 344M),
build/e2s3-rejected-base.txt; local build/m4.5e2/edg/probe41, probe41m, build/m4.5e2/tmp/{matrix41.log,probe41-open.log}.
Snapshots: refs/tmp/e2-edg40 (closed), refs/tmp/e2-edg41o (open; probe only), refs/tmp/e2-edg42d (open + debug fprintf; probe only, never to be composed). Nothing deleted.
