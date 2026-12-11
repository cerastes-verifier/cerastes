# edg-backend report 4 (M4.5f3 session 2, step 2): the joint proof on frozen b2 passes

Outcome: all five checks pass; nothing moved but F3's five programs. Binaries `build/m4.5f3/s2/frozen/b2/` (cerastes 118adeb99f9c). Outputs under `build/m4.5f3/s2/b2/`. No Silicon used. [R] throughout (commands below).

1. `python3 scripts/regen_vpr.py --out build/m4.5f3/s2/b2/vpr -j 6 --cerastes build/m4.5f3/s2/frozen/b2/cerastes` (b2/regen.log): 10272 expected, 10272 written, 0 missing, 212 s.
   `python3 scripts/vprdiff.py build/m4.5f3/s2/base/vpr build/m4.5f3/s2/b2/vpr`: 10274 compared (10172 in both): **10164 identical, 10 differences, 100 entries only in new (new tests)**. The 10 = F3's five programs in both modes:
   `pred_loop_pair`, `pred_loop_pair_alias`, `pred_loop_back_edge`(`pred_loop_pair_back_edge`), `pred_loop_back_edge_two_chunks_dropped`: vpr and map differ; `pred_loop_pair_two_nulls`: only in base (retired, deleted in the tree). Nothing else differs.
2. `python3 scripts/rejections.py build/m4.5f3/s2/b2/rejections.txt --bin-dir build/m4.5f3/s2/frozen/b2 -j 8 --base build/m4.5f3/s2/base/rejections.txt` (b2/rejections.log, 101 s): 3519 runs, 5517 lines (base 5489); the tool exits 1 because lines were **added**; **no base line removed or changed** (grep of the log: only `added:` entries, 28 = 14 tests x 2 modes). Added pins (tag, line, same in both modes), all in tests/memory/negative/:
   pred_seq_reject_check_getter cerastes-unsupported_annotation 80; pred_seq_reject_clause_arith, _at, _concat, _drop, _negative, _take, _unequal_of: cerastes-sequence 28 (the narrowed `_unequal_of` is now `sequence @ L28`: the file's expect already says so); pred_seq_reject_getter_ensures cerastes-sequence 26; pred_seq_reject_getter_node_predicate cerastes-pure_function 18; pred_seq_reject_getter_seq_param cerastes-sequence 24; pred_seq_reject_getter_value_param cerastes-sequence 24; pred_seq_reject_measure_arith cerastes-unsupported_annotation 58; pred_seq_reject_measure_other_instance cerastes-unsupported_annotation 58.
   F3's retired pin is not a rejection (it is a verify test), so it does not appear here.
3. `python3 internal/pending/m4.5f5/s4/tools/rejtexts.py build/m4.5f3/s2/b2/rej-out build/m4.5f3/s2/frozen/b2 -j 8` (3519 runs, all exit 2, 80 s); compared each file with `base/rej-out` ignoring the first (command) line: base 3491, new 3519, none only in base, **0 bodies differ**, 28 only in new (the pins above).
4. VIR self-test: yours (b2/selftest/, not touched).
5. `python3 scripts/run_tests.py --check-headers`: "8847 of 8847 headers ok, 0 orphan golden files, 1 skipped" (the skip: tests/differential/verifast).
6. Format: `$CERASTES_CLANG_FORMAT --dry-run --Werror src/backend/encode.cpp`: clean (my only source file; `scripts/format.sh` not run).

Processes: none left. Not run: anything with Silicon (not asked).
