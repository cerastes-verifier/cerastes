# Audit J, second round (point 2, and the merge 67c4f6525e of point 4): PASS

Tree join2-wt = 67c4f6525e, binary frozen/join2. No unsoundness, no lost hunk, nothing that verifies on one side fails on the join. 2026-12-27 19:55 to 20:25 New York.

## Why the two meet so little (by reading, each refusal run)
- A quantifier in code is a top-level `&&` conjunct only, and its arguments read no memory: `list_derefs` never finds a chain inside one, and one in front of a chain read is no `chain_condition`, so it is dropped from `C`.
- A loop with a step in it (a chain read, a written fold) is a predicate loop. It is refused beside a parameter's range, a pointer that is no holder, a structure or array local. So no loop has both a conditional step inside and a member read under a binder.
- An ordinary loop never holds a node behind a chain: an invariant that reads one is `permission`, with `C` or without.
- What is left: ordinary quantified loops and `check`s before, between and behind conditional steps, with lists that are locals of the function.

## Findings (none blocks)
- J2-1 (should fix, test): no file of tests/ or doc/ holds a written fold or unfold of a node and a `cerastes_forall` together. Ready: probes/m1.c (verified, both modes), probes/w1.c (five faults, all refused, both modes).
- J2-2 (note, older; same text and refusal on w0): the lint refuses legal text, `malloc` or `free` in a program with a global array of structures (lint_viper.py:5092 and 5451 want one leading `requires`, the emitter writes two). probes/gl3.c. No test has the form.
- J2-3 (note, older): no verdict in 290 s for probes/n3_wrong_fact.c (two lists with payloads). Its scalar twin has none on w0 either.
- J2-4 (note): probes/g1.c and gl1.c: `invariant-entry` in `main` for the zeros of a global array of structures; gl2.c, without a quantifier, fails too.
