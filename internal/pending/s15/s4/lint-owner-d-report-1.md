# lint-owner-d report 1 (S15 session 4): SF1 to SF5 closed; proof 0 new reports; both suites green; `final-head/` (SF1+SF2 alone) ready (09:14Z 2026-12-28)

[R] = read or run this session; [I] = inferred. Counsel calls: none. No Silicon run. Not run: `check.sh`, `test_run_tests.py`.
Files [R] (sha256): `final/` lint_viper 29fb00ef48b9, lint_mutate 174e5c331d09, test_lint_viper b847dd58ef6f, test_lint_mutate b0ad9e848cf5 (= worktree; `final/testdata_part_sp/`). `final-head/` f2f5169864ad, c6373a58cb83 (= HEAD), 6b0dcbb3588e, a8fa4620957f, + `testdata/part_sp/` (4 new files).
Proof [R]: `base/vpr` 18713 clean; `base/st` 5938 only "no MANIFEST"; 151 emitted `const_ptr_init_*`/`str_result_*` texts and 6 doc texts clean. Suites: `test_lint_viper` 3458/3458, `test_lint_mutate` 224/224, files unchanged (`suites-r1`). `final-head`: KeepRowOwnerTests + RoArrClassTests 22/22. `--check-headers` 15719 ok. New tests fail on the lint as found (16 failures, 4 errors).
Auditor texts [R]: p1_leaf and L1's seven exchanged texts refused; o4, o5, g9, g14, g16, g17 clean. Left: older shapes (g2: 6, g6/g7: 4, g5/g13: 2, o6: 1) and N7 (g4, global_external c++20: 1); none is new against the lint as found.

## May go in alone (f41651cd1b's rule; git add the 4 new fixture files)
- SF1: one order position per ghost NUMBER (the first of any of its leaves). SF2: `ro_ghost_at_leaf` (a ghost's `_m<k>..` = the trailing member path of its place), on every tie and on an untied ghost's keep row. A ghost with no `_m` says nothing of its place.
- Tests: 2 in KeepRowOwnerTests (+2 NAMES), 1 in RoArrClassTests; fixtures `ro_keep_members_apart`, `ro_keep_leaves`. `ro-arr-ghost-exchange` already covers SF2: no new class.
## Part P
- SF3 accepts `(G ? A : write) / 2` and `assert G ==> (perm(..) >= A)`, G the antecedent of one of the call's own `==>` rows (no perm/write/none/amt), only on a line with a chain for a place read out of `gp`; A passes the old rules. The call's rows are now found across an `if` of `assert` rows only.
- SF4 accepts `hv_g<k>_pre|_post` ==/!= `loc(GB_K(), 0)`, either order, k = gp's global number, in `__wf` only. Wider than `_pre ==`: real output has `_post` and `&N == gn` reversed [R `src/w1.c`]; `!=` there is [I].
- SF5: a store into a `v_ptr_*` field whose value, or a `?:` arm, is `ga_K`, `loc(block_of(ga_K), ..)` or `loc(GB_K(), ..)` is refused. New mutant class `ro-gp-address-stored`.
- Tests: 4 in PointerGlobalTests, 1 in RoGpClassTests; fixtures `ro_gp_guarded`, `ro_gp_guarded_range`, `ro_gp_wf`.
## For the orchestrator
- A guarded RANGE lend from a holder to a holder (g6, no `gp`) is STILL refused (4 messages; older than Part P: the group rows stand before the `if`), and so is a guarded `r == K[1]` beside a range atom (`src/g2b.c`: 6, base the same) [R]. A test of either shape fails the lint stage. Fail closed; M8 or a later lint part.
