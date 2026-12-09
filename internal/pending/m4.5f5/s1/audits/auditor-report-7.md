# Re-read AL-4 (M4.5f5 session 1, the LAST round of the lint item): the lint's fix at SNAP b7dde7a8
(saved by the orchestrator from the auditor's hand-back, in substance; auditor instance a36214720009ab368, Fable;
mutants V0, V1, V3 copied to build/m4.5f5/s1/audit-al4-scratch/v/; its other scratch in /tmp/.../scratchpad/al4/)

## Verdict
AL-3 issue 1 is closed in the lint: no form in the fix's territory passes the snapshot lint; no regression. No
blocking finding. Open: must-fail tests (two weakenings of the new rule survive all 21 TreeNodeTests; the four new TW
cases are not one-change twins).

## Issues
1. SHOULD FIX (in-scope; missing must-fail case) TESTS:26169-26191, LINT:6191-6193: every case puts the instance on the
   same clause line as the site; a lint computing `site_roots` per clause passes all 21 tests and reports 0 problems on
   V3_instance_on_pointer_line.vpr (S0_base with the root instance and its liveness joined onto the pointer `requires`
   line 38, the site on line 40). Silicon: V0_base 1 error, V3 and V1_two_lines_after verify. The snapshot lint refuses
   V3 with exactly one problem (the new rule): V3 is a ready one-change twin.
2. SHOULD FIX, lower: both fixture clauses the test selects are `requires`; a lint applying the rule to `requires` only
   passes; the snapshot lint does refuse the `ensures` forms (an older rule also fires there in the samples).
3. NOTE: TW6, TW8, TW9, TW5 are caught but each mutant is also refused by another rule (TW6: not the trusted typed
   view; TW8: atom beside an instance, missing map entries; TW9: no map entry; TW5: inhale without its tag). Real twins:
   TW8 on site_plain.vpr (join the cell of the `requires` at 106 onto line 105: one problem); TW5 with a
   `// cerastes:inhale-ok` tag (one problem); TW6 inherent.
4. NOTE: two more weakenings survive: only the first site root of the list (no case over `p_b__1`), only `PL_`
   predicates (no user `P_` predicate over a site's root).
5. NOTE (AL-3 note 4's "not determined"): bodiless contracts: any instance refused by an older rule (record 0069 item
   4); invariants: a site/carrier/liveness beside an instance refused; `__wf`: not determined (no `__wf` holds a
   predicate in the fixtures).
6. NOTE (pre-existing, S9): base and snapshot both pass AL-3's RA*, RF*, RG*, RL, RN, RT and al3 A1, A2, A4, A6, A9,
   F1-F4, G2, N1; tree/holder files with no base oracle that the snapshot passes: al2 m1/A13, A14, A19, m2/A21, A27,
   m5/N3, N7 and al3 Hd, He, Hf (already reported).
7. NOTE: `acc_duplicate`'s docstring states what the code does; body unchanged.
## Regression: none (by reading: one docstring and one `add(...)`; against the base lint over 18 + 73 + 20 mutants:
every base-refuses/snapshot-passes file is a tree or holder file the base cannot judge). Closed since the base: L_after,
L_before, al2 m3/L2_list_stack, o/O0_mut, o/O1_mut, al3 A3, A5, A7, A8, sil/RD_bare_dup.
## Reproduced: TreeNodeTests 21 OK; weakenings caught/surviving as above; T4, T4b one problem each; Silicon V0, V1, V3.
## Not run: the full lint test files (log read), the whole-regeneration lint (log read: 9458 clean), the token check
on mutants, C++20 forms, encoder probes.
