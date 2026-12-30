edg-backend-2, S19 session 1. W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19, S = $W/build/s19/s1.

OUTCOME: both tasks done. Part B's encoder and checker places are in S/q-wt (uncommitted); S/tools/unname.py is written (copy: W/internal/pending/s19/tools/unname.py).
ONE FINDING in Part A's code for you (below): an amount can be bound before an earlier call of the same expression.

PART B (S/q-wt; 7 files with il-analyst-Q2's, 622+/168-)
- encode.cpp, check.cpp: E1 to E5 and C1 to C4; question 2228 (on the left of `||`, a function not written `f` or `&f`, the lambda, keeps today's refusal, tag, line, first words);
  2227: fql_rej_in_do_once removed from selftest_cases32.inc.
- Differs from the edit list: (a) E3 and C4 leave an element address (`a + 1`) to the older rule: as listed, ptr_spec_reject_apply_unindexed_read.c would have changed its expect lines;
  (b) the new `pure` message is used only where the quantifier is under `||` or an arm; `!forall` there keeps the generic message (same tag and line).
- E3 also refuses a ghost initializer or assigned value (lowered as a `check`; base exit 3, now exit 2). The message names only `check` and `do ... while (0)`.
- Checked: build without warnings; format.sh --check conforms; cerastes-vir-selftest: 2011 rejection cases, 0 problems (S/q2/eb2/st.log);
  S/q2/eb2/rej.py: 336 runs, 12 not matching = the six flips in two modes (they now reach the solver, timeout 0);
  all test Viper: 19893 of 19893 .vpr and maps identical to S/base/vpr (S/q2/eb2/regen-cmp.log; regen.log);
  E22 probes S/q2/e22/*.c: every shape exit 2 (S/q2/eb2/e22/); a loop invariant with the same application still verifies; C4 seen to fire with E3 switched off (then restored, rebuilt).
- No test or self-test of E3, E4, C4, 2228 yet (invariant 2): probes to start from are S/q2/eb2/g/{gh_decl,pr_right,pr_arm,pr_left,pr_ens,atom_left}.c and S/q2/e22/.
  C4 cannot be reached from C++ (the encoder refuses first); its tag is the checker's unsupported_expression.
- Not run: run_tests.py, check.sh, the lint, run_selftests.py, any must-verify/must-fail pair in Silicon for the flips.

UNNAME (python3 S/tools/unname.py --test: ok)
  S/c2-st against S/base/st (self-test Viper): 6212 programs: 5232 identical, 968 restored byte for byte with maps, 12 refused (the finding).
  41 T-A programs x C23, C++20 (S/c2-bin against S/frozen/base): 82 of 82 restored. The c10_*8 ones were not compared (base .vpr 325 MB each).
  c2-regen not read (waiting for your word): python3 $S/tools/unname.py $S/c2-regen $S/base/vpr
  It does not invert item 9's added rows (they have no names): those programs will be listed as differing, to be looked at, as the record says.

FINDING (Part A, lower.cpp; not my file). Where one full expression makes two calls, a later call's `amt__` is assigned BEFORE the earlier call (e.g. c2-st/seq_two_calls_same.vpr,
hs_free_beside_other_block.vpr: `amt__1 := ..`, rows, `f_free__0(v_p__0)`, `f_use_live__1(v_q__1, amt__1)`). Record 0086 item 1's sentence "between the assignment and the call stand rows,
other such assignments and empty branches" is then false. The exhale is still checked, so I see no unsound proof, but the amount is the older state's and a verdict can change
(il-analyst-C2's unseq_keep_rd). The 12: seq_two_calls_{alias,distinct,owns_reads,same}, seq_measure_after_call{,_same}, seq_noreturn_recursive_call{,_same},
e2c3b5_seq_struct_cell_{below_ok,inside_fail}, hs_free_beside_other_block, hs_free_then_use_live. unname refuses them on purpose. With the moved read allowed, 10 restore exactly;
the two noreturn ones also have a field write between. What I would do: have il-analyst-C2 assign each call's amounts after the calls before it, or amend item 1 and then unname.

CLEANUP: removed worktree S/q2-test, S/frozen/q2test, lane binary q2a. S/q-wt/build/cerastes{,-fe,-vir-selftest} are now real files (were links to frozen/q, which is untouched);
q-wt/build/env.sh still points at frozen/q. No process of mine runs. No counsel calls. Part C's places and the proofs wait for your word.
