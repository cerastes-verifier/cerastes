# Auditor report A1L (M4.5e2 session 4): the Viper lint before Part C's commit
(Saved by the orchestrator from the auditor's hand-back. Outputs: build/m4.5e2/s4/audit-A1L/.)
Snapshot refs/tmp/e2-s4-a1l = 29af38f5, diff `aeffe16c -- scripts/lint_viper.py` (735+, 28-). Lines are the snapshot's lint_viper.py.

## Verdict
No blocking finding. No G rule loosened so that an unsound assumed fact, a larger amount, or an untagged inhale can
pass. No hunk in the inhale/assume tag rules, trusted method texts or position map. Two "should fix", neither a
soundness hole: one test infrastructure, one an R backstop gap.

## Reproduced (ran) / not reproduced
Ran: test_lint_viper.py 1606 OK + PartCKeepFactOffsetTests 7 OK (1,613 only through two commands: issue 1); report 8
item 3 (a)/(b): lint over build/m4.5e2/lint/vpr-final 216 files clean, over m7/vir-il76 4,077 clean; report 9's
headline: 4 problems in 220 files (ptr_spec_apply_quantified_callee_row.c L247/L248, both modes); base lint (aeffe16c)
refuses the offset keep facts, the second-pointer requires (L74) and call row (L163), the tie below the pointer, and
the snapshot admits them; own mutants on the three productions (below).
Not reproduced: lintcmp over the old corpus; the batteries r1_mut4, r1sub (247), l4sub (180), lint_mutate's old-class
battery; the unpatched counts; test_lint_mutate (59) and test_lintcmp (12).

## Issues
1. should fix (test infrastructure; a G rule's tests can pass vacuously): test_lint_viper.py:20559-20563,
   PartCKeepFactOffsetTests after `unittest.main()`; the plain command runs 1,606. Confirm "Ran 1613" on the committed tree.
2. should fix only if the rule stays a failing gate, otherwise note (R backstop gap, not G): `call_row_site_counts`
   (9946-9979), used at 10051-10054. On second_pointer_ok_c23.vpr: the call row's text moved to line 144 (20 lines
   before the call, before t__4/t__5/t__7 are assigned): base refused, snapshot admitted; the line made into a row of no
   call, `assert (G ? pf_firstnn__0(t__7, 4 - 1) : 0) == 2`, G gated by [loc(block_of(v_a__0), offset_of(v_a__0)+0), +4):
   base refused, snapshot admitted. Still refused: membership count 4->5, 4->3; pointer v_a__0; offset +1; temporary
   t__4; the row in a method with no later call (L242); the requires text as an ensures. Widenings: the first method call
   anywhere later lends its callee's atoms to every earlier `assert` with a user quantifier and a pf_ application; the
   temporaries resolve from single assignments anywhere before that call (9964), including after the row; `cross` is
   passed for every requires line (10054) and the site atoms are the method's atoms of either clause kind (10047-10050).
   Can it admit a row whose guard reads a membership of atoms not held at that row? Yes. Can it let an assumed fact
   through? No: every position this branch judges is Silicon-checked; f__wf lines and pf_ bodies take other branches.
   Silicon with a wrong membership: cells not held -> insufficient permission (fail closed); G weaker -> pf's own
   precondition checked (fail closed); G stronger/false -> the application becomes 0 and `(G ? pf : 0) >= 0` passes
   vacuously: THE GAP. For a call row harmless (the callee's requires is checked at the call); for a guarded application
   in a loop-entry or invariant-derived assert it would be a weakened check; the (pointer, count) check limits the wrong
   membership to an atom of the method, of the applied pf_, or of the next callee at its actuals; loop invariants have
   had the same admission (`cross`) since decision 0062 item 12. Not determined: whether a guarded application in an
   assert row is always accompanied by a separate obligation row for G (fixture: the check at L241 is unguarded, its
   obligation rows at 220-240); reading lower.cpp's lowering of an application in an invariant's entry row, or a Silicon
   mutant that swaps the membership in such a row, would settle it.
3. note (G territory, a tie's grammar extended): wf_fact_verdict 9474-9478: the scalar tie of an f__wf method may now be
   `hvq_p_st(offset_of(p) - e) == hv_k_st` (b5_wf_ties_wrong_c23.vpr:481; ptr_spec_wf_ties_wrong.c). Sound exactly when
   the scalar ghost stands for the read at that slot (record 0065 item 7, `*(p - i)`). The lint reads neither the sign
   nor e against the C read (`- 1` -> `+ 1`, `- 7` admitted); already so for any `+ e` in the base: the class is old, only
   the sign is new. Still refused: `offset_of(p) * 2`, `offset_of(p) - offset_of(p)`, a state-crossing tie. Silicon is no
   backstop (assumed requires; free ghost formal); the slot's correctness rests on the encoder and the must-fail test
   ptr_spec_wf_ties_wrong.c. Nothing to fix in the lint without the C side; on record as a G admission.
4. note (amount production; no soundness finding): _range_amount_inner 2818-2859, _offset_amount_windows 3169,
   lint_perm_locals 3214. Newly admits, for a base A between a group's shape row and its call, the minimum over
   loc(block_of(A), offset_of(A) + T), T the shape row's identifier; the zero-form slot is then refused for that A.
   Mutants on e2c3b2_reads_two_ranges_ok.vpr:126 all refused (T swapped/dropped/count local/literal/(t__2+1)/-t__2; slots
   on the other base; divisor 1; dividend write; amount above its shape row; offset slot without offset callee).
   Admitted, already so in the zero form: the guard's count is not tied to the range; which Perm local carries which
   range's amount is not tied. By reading: one identifier passed for two offset formals of one call puts both T's in
   offsets[A] (2856). None can make an unsound amount (a minimum of perm snapshots divided by >= 2; every use a
   Silicon-checked row).
5. note (kept-fact productions; tied, no finding): _keep_offset_interval 9414, wf_fact_verdict (d) 9552-9565,
   hva_fact_problem (iii) 11473-11491, method_offset_atoms 9320. Admitted only when a requires atom with an amount and
   its ensures partner have the same K and count text; zero form unchanged. (d) 21 fact-side + 7 atom-side mutants all
   refused; (iii) 14 mutants all refused; a pf_ with an atom at an offset refused by the pf_ shape rule. Residual in the
   shared reader _offset_range_bounds_problem (7838): K `1-5` passes (only a negative literal refused), the count's
   characters unrestricted (`n>0?n:0` passes): harmless for the kept facts (K, N must equal the atom's text); R for the
   range rows (the shape line `0 <= K` and Silicon stand behind it).
6. note (gate evidence): the patch README's "both lint commands clean on the session's final tree" (all3-a/b) vs report
   9's later "4 problems in 220 and 4 in 4,081" on its merged tree (reproduced the first). Not determined: clean over a
   full regeneration of the committed tree (check.sh's two lint commands settle it).
7. note (coverage): by reading, lint_offset_calls, lint_offset_loops, offset_row_problem, quantifier_tie_problem only
   add problems; quantifier_problem now ends in quantifier_tie_problem where it returned None: none loosens against the
   base. Their internal admissions not tested. Not determined by a run: that a bodyless method carrying an offset row is
   still refused by the trusted-text rules (range_atom_row_problem's second production, 8281).
Files: nothing written into either tree; outputs build/m4.5e2/s4/audit-A1L/; probe scripts in the auditor's scratchpad.
