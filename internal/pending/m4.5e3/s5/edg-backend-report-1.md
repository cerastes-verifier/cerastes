# edg-backend, report 1 (M4.5e3 session 5, phase A)

## Done
1. Tools: S/tools/ (session 4's, re-pointed to s5; README's first paragraph says what changed). memrun: slice cerastes-e3.slice, 12 GB session,
   10 GB a run; every script and Python tool sets TMPDIR=S/tmp; lane drivers name S/mutator-lane (lane_driver5.py and lint_survivors.py want a copy
   of scripts/ there); lint_weaken.py S/lint-owner/weaken; remove-kept.sh dropped. Watchdog pid 3649929, 14 h (setsid). One trial through memrun
   (planning/fx/b2_check_local_array.vpr, sil.sh): verified, 10 s. That was 1 verifier run against a share of "one short trial".
2. Gate design: S/edg-backend/gates.md (from reading and front-end probes of 134 program files on the frozen m3 binaries with the silicon_timeout hook; no prover).
3. Trial merges of HEAD (merge-tree): s15 c15f637a19: conflicts in scripts/test_lint_viper.py and src/viper/selftest.cpp only; cxx-library ea5ea37979:
   clean; m5b-keep-written 6101f599a3: clean. Branch tips as of 21:1xZ; J itself does not exist yet.
4. S/tools/joinJ.sh <J> [regen jobs=10] [rejection jobs=2] (merge, submodule pins, bootstrap, baseline.sh base, cmpbase.sh) and S/tools/cmpbase.sh.
   shellcheck clean; cmpbase.sh dry-run (m3-v0 against itself): 18896 + 6050 Viper, 7120 refusals, 10358 rows, 0 differences. joinJ.sh NOT run.

## Functions of Part A1 in the four trees (text compared with the merge base 9a8af61c23; funcs.py)
| file | functions | s15 | cxx-library | m5b | ours since the base |
|---|---|---|---|---|---|
| encode.cpp | forall_site_read, forall_body_ok, forall_base_ok, application, member_argument_position, ordinary_contract, reject_named_array_in_contract, reject_marked_read | same | same | same | changed |
| encode.cpp | forall_site, forall_loop_body_ok, forall_multi_class_why, expr, clause_bool, contract_read, strlen_count_ok, count_text, index_text, spell_formals, read_forall_function | same | same | same | same |
| check.cpp | forall_node, apply, marked_reads | same | same | same | changed |
| check.cpp | expr, forall_multi_class | same | same | same | same |
| lower.cpp | fq_check_rows, forall_expr, contract_read | same | same | same | changed |
| lower.cpp, check.cpp | every inv_* and fq_* | none listed as changed by the three | | | |
s15 changes encode.cpp (+1543 lines), check.cpp, lower.cpp, vir.cpp/vir.h elsewhere; m5b 3 lines of encode.cpp; cxx-library only driver and system_read/verify_config.

## For the orchestrator
- gates.md differs from il-analyst-v's a1-check.md only in small points (its section 6); none needs a decision unless the raw text of
  forall_reject_old_argument / forall_reject_base_loaded should stay byte-identical: the plan and common.md allow "text only", I split the texts.
- Not in common.md's refusal list but follows from it: a bool argument that is an atom (`cerastes_owns(*n)`) reaches today's reads test, so the new
  gate must be a positive list of node kinds, not "drop reads_heap".
- `cerastes_forall(f, s->items, s->top)` with `items` an array MEMBER is the accepted form; an `int *items` member as the pointer argument stays refused.
- m5b moves the EDG pin to 9613577df0 (on the fork's cerastes, pushed): joinJ.sh moves W's submodule to J's pin (bootstrap.sh would not) and only if
  the submodule is clean.
- Re-wording the stale member-array refusal in E (encode.cpp ~2627) changes no test's text (no file of m3-v0/rej-out prints it).
- counsel: 0 calls.
