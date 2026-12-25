# Audit Q3 (75 minutes): a getter that returns or compares a callback (record 0076 item 24, (iii))

You are the soundness-auditor, a fresh instance (on Opus: question 1401). Read `$S/briefings/common.md` (W, S, the machine rules; you cannot write in `$W`: probes under `$S/audit-q3/`). Then record 0076 items 2 to 11 and **item 24**; 0062 items 3 to 6 and 9 to 11; 0070 items 8 to 10; the advisor's report `$S/advisor-report-1.md`; the agents' reports; `$S/interface-notes.md`; the report of the audit before you, `$S/audit-q12/report.md`.
**What is audited:** the snapshot named in my message, its own frozen build.
**Attack:**
1. **Value identity.** `g(h) == cerastes_old_value(g(h))` across a call, a loop, a `fold`/`unfold` in between; `g(h) == cb` with `cb` assigned later; `g(p) == g(q)`; a value of another file; a callee without the clause in its `ensures`: is anything known after the call that is false when it runs?
2. **Definedness.** The getter applied where its instance is not held, over a null pointer (nullable and not), an unwritten member, under a guard whose default is 0: can the default 0 be taken for "no callback is set" and prove something false (`g(h) == NULL` where `h` has no instance)?
3. **K.** A getter of K2 over a member of K1 of one signature; two declarations of the getter; the arms of `?:`; a comparison of a K1 application with a K2 value, in both languages.
4. **A designator in a getter's body** is a conversion: the function is proved against K, is escaped, and is converted before the completion point also where the getter is read late; the exemption of question 834's scan for a getter's comparison.
5. **The `ensures`** (`r != NULL`): proved where the predicate does not say it? Assumed by a caller before it is proved, or with an infeasible `requires`?
6. **What it lists as refused** (item 24): can one come through by another spelling (a macro, a comma, a cast, `?:` in the contract, C++'s `bool` conversions, `auto`), and does any end in exit 3 instead of a refusal at its line?
7. **Vacuity** probes in every positive test of `$S/test-mutator/Q3`; natively, a verified program whose binary breaks a `check` is the finding that counts.
Share: 5 verifier runs at a time, each through `$S/tools/memrun`. Report: write it to `$S/audit-q3/report.md` and hand it back: the verdict first, blocking items (each with its program and what the binary does), should-fix items, what you found sound, what you did not get to, the runs.
