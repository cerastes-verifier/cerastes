# lint-owner report 4: Audit L F1 mended in W (for Commit L)
1. Fix [R]: `scripts/lint_viper.py` `_landing_scope_exits`: the `assert false` waiver only when `pt == landings.fall` (and its docstring). Auditor's mutant refused (:85), unmutated clean.
2. Diff vs refs/tmp/s12-s1-L1: lint_viper.py +3 -3; test_lint_viper.py +5 -1 (twin: passes on the ref lint's text = fails there); new scripts/testdata/returns/aggregate_array_if_block.{c,vpr,.map} (base emitter + move_ret.py; a correct program, the read is inside the block). Battery (S/tools, not in the ref): +1 mutant.
3. Only methods with a landing reach the line [R]: its one call is lint_viper.py:10027 `if landings is not None`; return_landings gives None where no `l_ret__` is named (:22869).
4. Proofs in W [R] (lint-owner/f1/): test_lint_viper 2648 OK; test_lint_mutate 107 OK; 0 refused over moved/vpr 113, moved/st 37, regen1 113, st6 s12_* 38; battery 40: 33 refused, the same 7 clean.
5. All 552 testdata files: returns/ 0; the other 66 problem lines are byte-identical to the base lint's (deliberately bad or map-less fixtures).
6. NOT 0: new-tests/vpr (90): 2 refused, `tests/memory/negative/loop_return_frame_freed_in_loop.c` (c23, c++20), forperm exemption without `offset_of(q) == 0` at the `abort()`.
   Not S12's and not F1's [R]: the base lint on the base emitter's text refuses it too, and also a probe with no `return` in the loop (f1/freed/nort.c): a false refusal of an `abort()` leak row on main.
   check.sh's lint stage will fail on this new test. My proposal: the test-mutator rewrites it without `abort()`; the lint gap gets one row in internal/questions.md. Not fixed by me.
Next (on resume): the same fix and fixture in C with the emitter's text; C's test_lint_viper has 6 failures, all one fragment ("none of the four" -> "three").
