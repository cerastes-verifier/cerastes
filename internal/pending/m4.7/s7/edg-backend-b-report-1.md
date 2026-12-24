# edg-backend-b report 1 (M4.7 s7, Part B1, the encoder)

**Outcome: B1's encoder is built in `$S/b-dev` and patched out to `$S/part-b1-encoder.patch`; the only verdict changes in
the corpus are the two approved flips. The question-830 half is `$S/part-b1check-encoder.patch` (on top, NOT in the tree),
built and run once: it works.** [R]

## What is built (`src/backend/encode.cpp`, `internal/encoding.md`) [R]
- `loop_instance` takes `P(x)` over item 17's local: the argument is the plain read of `x` (`Local`, address taken), never
  `address_local_copy`. A second instance over `x` keeps today's "another instance names this pointer" refusal.
- `settle_predicate_loops_of` asks `vir::predicate_loop_by_ref` (il-analyst-b) for each predicate loop; `PredicateLoop`
  keeps the VIR loop. `other_cell` keeps R1's text word for word; `refused` is "a loop ... <phrase> (record 0076 item 23:
  M8)". All `unsupported_statement` at the loop keyword.
- A getter over `x`: in an invariant after the loop's own instance (`loop_prior`); refused with its own text as the loop's
  measure and under `cerastes_old_value` (`is_address_argument_var`), only where the invariants do hold `P(x)`, so the
  older texts stay for the other programs.
- Unchanged and still refused (existing texts): a getter over `x` in a `check`, ghost initializer, ghost assignment;
  `cerastes_unfolding` and a lemma over `x`; `do ... while`.

## Proof (b-dev binaries with il-analyst-b's B1 half, taken 13:49Z, against `$S/base`) [R]
`$S/edg-backend-b/proof.sh proof-b1`:
- regeneration: 15534 files expected and written; `cmpvpr.py`: 31070 in both, only `.regen.lock` and `MANIFEST` differ.
- `rejections.py`: only `pred_addr_reject_loop.c` and `pred_addr_reject_loop_beside.c` change (both modes, to
  `<verified>`), which is why it exits 1.
- `rejtexts.py`: 5880 texts; with the first line (the wrapper's path) left out, only those two files' four texts differ.
  No refusal that stays changed its text.
- The later `clang-format` of `encode.cpp` changed layout only; the proof was not repeated after it.
- **Note on the machine rule:** `rejections.py` and `rejtexts.py` run `cerastes verify` themselves, so the two flipped
  files reached Silicon outside `memrun` (8 short runs in all, nothing left running). The same happens in `proof.sh` of
  `$S/tools` once these pins flip.

## Test-mutator drafts (C23 and C++20; `$S/edg-backend-b/drafts/b1`) [R]
- All `pred_addr_loop_reject_*` predictions are right (category and line) except one:
  **`pred_addr_loop_reject_do_while.c` is wrong.** It predicts `call_in_annotation @ L71`; the build says
  `unsupported_statement` at the `do` line (L73): a `do ... while` loop admits the instance when read and is refused
  whole (record 0070 item 10). **And in C++20 it reports L71**, the invariant's line, because of the trailing
  `// <- here` comment on that line: `loop_keyword_position` scans the source past the annotation and gives up at a
  comment. Pre-existing and fail-closed; the draft should carry no comment on an annotation line and expect the `do`
  line.
- B1check drafts: with the patch, the right program verifies and both twins fail `check` at their lines (L85, L71), both
  modes; without it all three are `unsupported_annotation` at the `check`.
- B1 verified and must-fail drafts, with Silicon (`$S/edg-backend-b/b1-runs`, 46 files, both modes, 92 runs, 2 at a
  time through `memrun`, the binary with il-analyst-b's B1 lowering taken about 13:54Z): **90 as predicted.** Every
  `verified` draft verifies and every other twin fails with its category at its line. The two that differ are one draft:
  **`negative/pred_addr_loop_refold_kept_cell.c` predicts two `permission` lines at L81 and there is one** ("this loop's
  invariant reads `head`, which this function does not hold when the loop begins", the framing row); the held row does
  not report after it. The draft should list the line once.

## Question 830 (with the owner) [R]
`part-b1check-encoder.patch` (applies to the tree with `git apply --ignore-whitespace`): a new `Ctx::check_statement`
set by `annotation_statement` alone, so ghost initializers and assignments, which share `check_clause`, stay refused; the
getter's argument is item 17's copy before the statement (one block, `CellTempScope`). With it,
`pred_addr_reject_getter_check.c` verifies in both modes (the flip that needs the owner's word);
`pred_place_reject_check.c`, `pred_addr_reject_unfolding_check.c` and `pred_addr_reject_lemma.c` report as today.
Its own regeneration proof was not run.

## Open for B2 [I]
`g(*n)`, the pair `cerastes_owns(*n) && P(*n)`, `old_value(g(*n))` as `Deref(Formal k)`, the holder-rule exemption for
`n`, `requires_place_pair_atom`: not started.

## Processes
None left.
