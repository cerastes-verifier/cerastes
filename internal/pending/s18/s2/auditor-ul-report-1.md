# Audit UL (Opus), S18 session 2, snapshot ab1a8ba755, 2026-12-27 16:53 to 17:10 New York

VERDICT: the lint half PASSES, nothing blocking in scripts/. One BLOCKING found on the way in the source half (check.cpp, Audit U's): a conditional chain read directly in a `case` is refused.

1. BLOCKING, not the lint: src/vir/check.cpp, the Switch arm's own walk of `s.body->stmts` (loop at 9562) calls `child(*c)` without `chain_condition_rules`; only the Block arm calls it. So `when_seen_` lacks the
   step and 9196 reports "a condition on a statement that is no direct statement of a block". frozen/w0 emits Viper for the same files, frozen/u1 refuses them. Repro: probe/case_min.c, probe/case_ret.c;
   probe/case_brace.c (the same with braces) passes. Fail-closed, but a regression. Fix: `if (c->when != nullptr) chain_condition_rules(*s.body, *c);` before that `child(*c)`, plus a must-verify and a must-fail test.
2. NOTE: more than about 990 nested `&&` in C end in a RecursionError in `and_chain` (deep.py: 900 fine, 1500 not); the test of a long condition calls `chain_condition_problem` alone. Fails closed.
3. NOTE: mutants not there: lint_mutate a `v_` name the method has not; viper_mutate one disjunct of a merged `a || b` dropped. The three new viper_mutate classes have no self-test in the snapshot.
4. NOTE: viper_mutate.py's skip message still says "holds no kept walk and no freeze".
Scripts and probes: this directory (ref.py, fuzz_file.py, deep.py, battery.py, mutcheck.py, probe/).
