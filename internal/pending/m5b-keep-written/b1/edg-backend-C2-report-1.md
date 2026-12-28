# edg-backend-C2, report 1 (M5b keep-written half B, b1): Commit 2 anew, hand-back

**Outcome.** The computed null (2018), the picked address (2020) and the computed member (2021) are closed. Final build S/frozen/dev17; S/drafts/commit2.diff anew (applies to 96b99e7772, format clean; commit2-generic.diff unchanged). Audit E's holes are not touched.
**One new refusal of an ordinary program, mine, fail closed, to be decided:** C only, `const struct S u = {-1, 2}; struct S t = u; return t.x;` (automatic `u`) verifies on the base, dev17 refuses it ("computed without keeping what was written"). No test has the form. Cause: counsel's point, an automatic source's folded leaf is held like a temporary's (`!of_static_storage(agg)`, the `judged_leaves` call in `ReadThroughExpression::read`). One-word fix: pass `false` there (u's declaration checks the obligations; counsel knows no wrong program behind it), then regenerate.

**Proof on dev17.** Regeneration 17,909 identical to step0/base. Rejection texts 6,720 against step0/tip: 0 differ (the first line, the command, left out). (dev16 had 8 true differences, one exit 3: fixed.)
62 wrong programs, 12 file-bound files: refused. Drafts: only Commit 3's files differ. 42 everyday null/address shapes: as on the base.
**Not run:** Silicon, run_tests.py, run_selftests.py, check.sh, lint, docs, Audit E's programs. Nothing of mine is running. Counsel: 1 of 3.

**Paths closed, with programs** (S/orch/f0 unless said):
computed null: a1, a2, a6, a4.c, S15's scalar/struct_base/mut_arr; address as initial value: c2, c3; member and `S{..}.p`: drafts/tests/memory/*; folded lists: b1 to b7, now refused by their own leaves (`judged_leaves`, verified files only);
null through a system header's `const` pointer (counsel's finding 0b): accepted by base and dev14, refused now. Other readers: readers.md, one line each. C3 gate: a global is asked "root?" first.
S/unjudged.md: four harmless classes; the comparison is not kept as a gate. It wrongly counted `sizeof` operands as judged (Audit E, B2).

**For edg-backend-C3.**
- `string_token_written` (B1): untouched by me.
- `reject_computed_sizeof_operand` (B2): untouched; it judges the operand's type and side effects only, and none of my null, address or leaf checks reaches inside an operand.
- A computed null or address is a NOTE (`note_constant_not_kept`): it prints only when nothing else is refused, and the value goes on. A `reject` there changed 8 rejection texts; a `nullptr` return without a `reject` gave exit 3 ("a contract clause was dropped").
- The gate: I changed only the root-first order. Its two messages `kLibraryNoexcept` and `kTemplateArgumentNotKept` are reached by no program of mine.
- Should-fix 2 (`expr_node_from_constant` in the null and address functions): kept as S15 took it; ours replaces theirs at the merge, so `written_expr` is free to use.
- Counsel's note, no program: `counted_count_allocation` and `allocation_view` take the folded size; nothing proves it equal to the encoded expression.
- The scratchpad is shared between agents: my run.sh was overwritten once; use names of your own.

Files: S/edg-backend-C2-state.md, readers.md, unjudged.md, counsel-edg-backend-C2-1.md; logs S/dev-run/{regen,rejtexts,wrong62,filebound,drafts}-final*.
