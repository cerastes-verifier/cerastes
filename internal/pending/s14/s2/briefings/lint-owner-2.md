# lint-owner, briefing 2: the guarded `unfold` before a `return`'s rows (question 1421; Commit E), after Part F's lint

The rule: `$W/internal/decisions/0071-recursive-owning-fields.md` item 6, last bullet, and item 14, "Added by S14 session 2"; record 0038 item 9a(4). The text: `$S/part-e-rows.md` (il-analyst-l-b), and his regeneration.
1. The shape: `if (((p != null) && (perm(<first link cell of p>) == none)) && (perm(P(p)) >= write)) { unfold acc(P(p), write) }` (his real text wins in spelling), `p` a formal or the result, `P` that pointer's node predicate, directly before the first block row of a `return`'s tail, of a landing, or of the body's end. In a method whose `ensures` holds no block site over a node it is refused; **where the `ensures` holds one it is required** at every return tail that holds that site's block rows (presence: a dropped one makes a correct program fail, no wrong one verify, so say if the presence rule costs more than it gives).
2. Refused: another pointer or predicate, a missing or weaker guard, another place (behind the first block row, behind a leak row, inside a `while`, before a call), a second one for the same site.
3. `lint_mutate.py`: classes for these; tests.
4. The base's texts have no such line: from Commit E on the lint need not accept a `return` tail without it.

## For the second instance (role name `lint-owner-b`)
You take over the Viper lint from lint-owner: `$S/lint-owner-state.md`, `$S/lint-owner-report-1.md`; read `$S/briefings/common.md` first, `$S/briefings/lint-owner-1.md` for the files that are yours. The text of the block stands in `$S/part-e-rows.md`; il-analyst-l-b's side tree `$S/il-analyst-l-b-wt` and his outputs `$S/il-analyst-l-b/{vpr,st}` hold a regeneration with it (his report 1 says which is final).
- **Two commits share your files.** Commit 3 (Part F) is what stands in `$W/scripts` now, with the fixes that Audit FL (running, `$S/audit-fl/report.md`) may ask for: those you make in `$W/scripts` when I send them. **Commit E's rule you develop in a copy**, `$S/lint-owner-b/scripts/` (a copy of `$W/scripts`), and hand over as a patch against `$W/scripts` as it then stands.
- Proof for Commit E: his whole regeneration and self-test files clean under your copy; the base's texts are no longer all clean (point 4: the presence rule): say how many methods; every altered block refused; `test_lint_viper.py` and the classes of `test_lint_mutate.py` you touch.
- The sentences for `internal/notes/s9.md` (what stays admitted): in your report.
Report 1: `$S/lint-owner-b-report-1.md`.
