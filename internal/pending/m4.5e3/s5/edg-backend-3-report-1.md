# edg-backend-3, report 1 (M4.5e3 session 5): Commit 7's proof, floors, probes; Commit 8's texts

S = W/build/m4.5e3/s5.  Times UTC, 2026-12-28.  Nothing committed or staged by me.

## Commit 7: PROOF READY, verdict PASS (S/asm/verdict.txt)
- Against S15's proof of J2 (S/base links): Viper and maps 38,684 compared, 0 differ (138 new); self-test 12,252 compared, 0 differ (78 new); raw refusals 7,270 compared: 6 text only (const_stat_struct_reject_quantifier, forall_reject_base_loaded, forall_reject_old_argument, both modes), 0 otherwise; 4 retired = F-4; reject_pure_forall_argument_reads_memory byte-identical.
- Driver: S/frozen/asm; build/cerastes and cerastes-fe after the last source change have the same sha256 as frozen (only the self-test binary differs, il-analyst-v3's two cases).
- Self-test on the final tree: S/asm2/st, 6165 lowering + 2005 rejections, 0 problems, 12,330 files identical to the proof's.
- Lints on lint-owner3's FINAL lint_viper.py (16854e8e57): asm2/st 6165 clean, asm/vpr 19411 clean, asm3/vpr (6 tests changed after the freeze) 10 files clean.  Headers ok (16,087).
- S/asm/steps.txt keeps the two old lint lines as comments: I stopped the first vlint (old lint file).  Then proofJ.sh itself was SIGKILLed (rc 137) during "headers", not by me, cause not seen (no journal line); the remaining steps ran by edg-backend-3/proofJ-rest.sh.
- cmpJ.py now takes both roots of the baseline (s15/build/s15/s5/j2-wt and s15; vlibc paths in maps are s15's); proofJ.sh also writes a front-end wrapper beside the frozen binaries (rejections.py wants one).
- check.sh floors: VIR_CASES_MIN 6165, VIR_REJECTIONS_MIN 2005.  tests/README.md conflict resolved.

## Static stages (S/tools/static-stages.sh, 23:05Z; cheap ones and the docs again 23:36Z after the last page and lint edits)
All green (shellcheck, format, py_compile, paths, headers, doc examples and --html, vlibc contracts, mutate --validate, check_parts verify, edg config/options, vlibc headers, walker oracle, build_docs) EXCEPT `edg_tree.py check` and `vlibc_tree.py check`: this worktree's submodule clones have no remote-tracking refs; the pins equal main's (edg's is on origin/cerastes per the main checkout's clone).  I did not fetch.

## const members as counts (S/edg-backend-3/cm/; frozen/asm)
- Verified, both modes, native gcc/clang/g++/clang++ exit 0: automatic (check, loop invariant), `const` automatic, by-value parameter, pointer parameter (owns; reads), nested global member, static global, static local; heap (C only).  C++ `constexpr` count, folded: accepted (question 1971 (a)); wrong twin `check`.
- Refused: `static const` count in code and in a contract (1971); count through a loaded pointer (1987).
- Must-fail twins all fail: check, uninit, postcondition (+permission), precondition, check (global, by value), invariant-preserved, heap check + uninitialized, a write of the const member behind a cast = permission.  No wrong program verified.
- With `owns(*p)` an `ensures` must restate the count's bound, or `permission` (fail closed); the same with a non-const count (p_bare_mut.c), with `reads(*p)` not needed.
- Cost: one file of 7 such functions + main did not end in 300 s, main with 6 callees 191 s (c23), each part about 10 s (several such structures in one method: S15's known cost, not attributed further).
- Run step 4c (tests const_mem*forall*) skipped on the coordinator's word.

## Docs and trial merges
build_docs rc 0, check_doc_examples --html 0 problems (last 23:36Z).  merge-tree (W as of 22:45Z) with m5b-keep-written 5a4d6e5099 alone: clean; with cxx-library ea5ea37979 alone: clean; all three: 6 conflicts, all m5b against cxx (verifying.adoc, test_run_tests.py, il_query.h, verify_config.h, driver/selftest.cpp, two_readings.h).

## Commit 8's texts: READY 23:31Z
- S/edg-backend-3/c8.diff (src/backend/encode.cpp, src/vir/check.cpp, src/viper/selftest_cases37.inc), applies on W (`git apply --check` ok; W's src unchanged since its base 1c6e10f9df).  Tree: S/c8-wt (worktree, built).
- Format clean, build -Werror ok; self-test 6165/2005, 0 problems, 12,330 files identical to Commit 7's; raw refusals 7,276 runs (S/c8/verdict.txt): 19 texts in 12 files changed, exit, tag and line the same everywhere.  Not run: regeneration and lints for c8 (refusal texts only).
- S/edg-backend-2/t-f-commit8.md: S15's two files added (const_mem_reject_array_global.c L19, const_mem_reject_array_local.c L18), note on the search on the joined tree.

## Counsel
No call.

## Left
Worktree S/c8-wt; refs refs/tmp/e3-trial, e3-trial-m5b, e3-c8base.  No process of mine running.  lint-owner3's 16 fixtures and suites are his (not checked by me).
