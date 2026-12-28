# edg-backend-C, report 1 (M5b keep-written half B, b1): Commit 2 drafted
**Outcome:** built in S/dev. All 62 wrong programs refused (exit 2). Regeneration equal to the base byte for byte (35,818 .vpr/.map); all 6,720 rejection texts equal to S/step0/tip. No prover run. No wrong program seen verified.
Diffs (apply to 96b99e7772, format clean): S/drafts/commit2.diff; commit2-generic.diff (src/driver only; `--selftest` 1381 passed); bound_constexpr_array.diff (also inside commit2.diff: drop that hunk if S15 lands it first).
**After the last full runs, one edit:** a `__FILE__`-family string under `sizeof` in a bound is refused where the bound is read (test-mutator's reject_constant_file_length_wrong needs it). Checked on targeted programs only; no file under tests/ or doc/ has that shape.
**Where the record's text did not fit (please decide or record):**
1. C1 (e) "read as an expression": `p = origin` (const_objects.c), a temporary `S{1,2}`, `S b = S();` (struct_value_cpp.cpp): the object's / written list is judged and compared (or all zero), then the folded list is READ (not "never read"): same Viper. Difference in values = internal error.
2. "unfold_aggregate opens enk_temp_init": doing so VERIFIED three rejected tests (reject_struct_value_cpp_init_arg_empty/_nested, struct_array_reject_temporary_in_initializer). unfold is as before; the temporary's list is judged as in 1. Opening it is the owner's flip.
3. C3 (ii) "written position": `__FILE__`, a macro to it and `-D` all HAVE original positions; the test uses the macro invocation records (predefined / command line refused; `#x` accepted).
4. `int a[sizeof "ab"]` in a function: the reference's `sizeof "ab"` meets the sizeof rule: accepted in bounds only (BoundRead).
5. C1 (g) range end is passed by the constant, not the node (the walk can meet it first). (e): dik_nonconstant_aggregate counts as "a constant".
6. C6 never reported in any probe: the encoder already refuses noexcept, side effect first (rows 35, 36, 50). Its message has no test.
**Probes.** S/orch/file-bound: p_base/check/d/direct/macro/name/static/typeop/version and u.c refused L6/L5 `unsupported_type` (C1 (a): the reference's `sizeof(char[N])`); p_member `unsupported_declaration`. C3 alone: file-scope `char a[sizeof(__FILE__)]`, `typedef __typeof__("abc") T`.
const_stat_reject_constant_dropped.cpp: 13 units alone, each refused at its line, exit 2 (static_assert unit: front end's own error first; with `g.x == 1` the encoder at L168). dropped_bound_wrong units all refused; L60 exit 2 (tip 3); rows 27,29,47,48 exit 2 (no inconsistency on an already refused line).
T-W (S/tw-final.txt), first rule: bound list 1-19,24; kept call 25-34,41-49,51-61; library size 38-40,62; noexcept side effect 35,36,50; front end 175 21,22; comma 20; enk_sizeof 23; conditional_t 37.
Miss refuses: literal mark ignored: 62/62 and 60/60 sampled verified tests refused. Without 0035: 62/62 refused, 30 of the 33 by C1's message, rows 27/47/48 by the bound list.
**Readers:** S/readers.md, none unsettled. S15's read_*_global_init untouched (containers judged in the five collectors).
**test-mutator drafts:** differ only where expected: array_bound_sizeof_operand(+wrong), reject_array_bound_operand_side_effect (Commit 3); pop_macro_redefined is a warnings test. 8 fixture drafts not run.
**Not run:** Silicon, run_tests.py, run_selftests.py, check.sh, lint, docs. Counsel calls: 0 of 3. Nothing of mine is running.
