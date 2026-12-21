# test-mutator-668 (M4.6 session 9): the tests of question 668's fix (a parameter's place lent beside a held group)

Read first: `$S/briefings/common.md` (S = `$W/build/m4.6/s9`). Role `test-mutator-668`: report
`$S/test-mutator-668-report-<k>.md`, state `$S/test-mutator-668-state.md`, scratch `$S/test-mutator-668/`. **Machine
share: 2 verifier runs** now (probes on `$S/frozen/base/`), more when told.

**Your files:** new tests `$W/tests/memory/heldgroup_lend_*.c` and `$W/tests/memory/negative/heldgroup_lend_*.c` only
(another test-mutator owns question 663's `trusted_ptr_cmp_*` files; never touch them). Nothing in `src/`, `scripts/`,
`doc/`.

**The fix** (record 0075 item 9, the paragraph "Amended in session 9 (question 668 ...)": read it; it wins): a function
that holds a group (a string literal's or a read-only `const` global's) and lends a place of its own parameter to a
callee (`owns(*p)`, `owns_range`, a `reads` cell of the group's field; a row `m[0]` into `strcpy`; `p + 1`; `&s->a`; and,
on the owner's answer to question 670, a pointer local initialized from such a place and never assigned,
`int *r = p; set(r);`) ended in an internal check (exit 3); the fix lends the place's own amount. The design and its
test list: `$S/668/design-668.md` §7 (and §2.2's table: which sites qualify), its probes `$S/668/p/` and hand-edited
Viper `$S/668/e/`; Audit D2's `internal/pending/m4.6/s8/audits/d2/cell_beside_lit.c`, Audit A2's
`internal/pending/m4.6/s8/audits/a2-probes/rows.c`.

**Write, pre-registered** (each header's `Pre-registered ...` line before any run of the fix's binary):
- must-verify for each qualifying form of §2.2 beside a literal and beside a read-only `const` global (int cell,
  pointer cell, `char` cell `reads` of the group's field, `owns_range`, the A2 row into `strcpy`, `p + 1`, a member, a
  loop form, two groups, a callee that holds another literal, the never-assigned pointer-local copy), each with a
  must-fail twin at a marked line (a wrong value read back, a callee that keeps the cell, a write through a `reads`);
- **real-alias twins** (design §7 and the advisor's list): `p` really points into the literal or the `const` array
  (a caller passing the literal or `K` where the parameter is `reads`; a write through it must fail `permission`), the
  callee keeps or writes the cell, the callee also holds the group;
- the pointer-local forms that stay out (assigned after its initializer; initialized from a literal, which must keep
  its current verdict: `tests/memory/lit_reads_star_param_pointer_local.c` is the suite's); pin each as it behaves on
  the fix's binary later;
- no test may expect exit 3 (the harness fails a tool failure); a form the design says stays exit 3 is reported to the
  orchestrator, not pinned. The design's warning: no keeping-callee twin for `reads(*p)` of the group's field (it ends
  in exit 3 beside the user's error).
On `frozen/base` every new must-verify ends in exit 3 today: record that (it is the limit being fixed). Then hand back
report 1; the orchestrator resumes you when the fix's binary (`$S/frozen/q/`) exists, for the runs (`wrap_run_tests.py`,
one runner in the session: ask first) and `viper_mutate.py` on the new must-fail tests.
