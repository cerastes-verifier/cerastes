# Audit Q3 (M4.7 session 8, soundness-auditor, Opus): record 0076 item 24 (iii), a getter that returns or compares a callback

Audited: refs/tmp/m4.7-s8-cq3 (df13918a97), run on the frozen build S/frozen/cq3; base = S/frozen/base. S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s8, A = S/audit-q3. Everything is [R] unless marked. 2026-12-25 00:29Z to 00:50Z.

## Verdict: PASS. Blocking list: empty.
No program was found that this commit verifies and whose binary breaks a `check`. No inhale, assume or axiom is added (the lowering's diff is two guards that write *less*: no result tag, no range).

## Should fix
1. **cq3 holds no C test, no page example and not the deletion** (invariants 2 and 8, as in cq1 and cq2): `git ls-tree` of the snapshot has no `getter_cb` file, and `tests/memory/negative/fnptr_pred_reject_getter_reads_callback.c` still stands there and now fails (it is accepted). `test-mutator/Q3` (with `DELETE.txt`) must be in the same commit.
2. **A right getter can end in exit 3, and (iii) makes that easier to meet** (fail closed; the known limit of notes/m4.5f1.md S56 (c) and question Q-s2-4). When the predicate's clause decides the getter's condition and the dead arm reads memory, Silicon warns "Could not resolve expression ... during the axiomatisation" and the driver accepts that line for `pf_` functions only:
   - `A/p/dd1_idle_int.c`: `idle(h)` says `h->cb == NULL`, the getter is `h->cb == NULL ? 0 : h->k`
   - `A/p/dd2_fixed_int.c`: the clause `h->cb == good`, the getter `h->cb == good ? 1 : h->k`
   - `A/p/dd3_armed_K.c`: the clause `h->cb != NULL`, the getter `h->cb == NULL ? h->k : 1`
   Silicon itself exits 0 on all three; the user sees "Silicon's output is not a banner and one verdict", with no C line. Older: `A/p/w2_dead_null_int.c` (an integer getter) does it on the base too. A constant in the dead arm is fine (`dd6`), and so is a dead `&&` (`dd4`).
   What I would do: no driver change now (Q-s2-4 settled that); add this form to the entry in internal/notes/m8.md, which today names the sequence getter only, and to item 24's text.
3. **Three sites have no C test of their own** (each behaves right today):
   - an arm of `?:` of another function type in a getter (`A/p/k5_arms_k1k2.c`, `k6`, `k7`), which item 24 lists as a site where K is compared; `_reject_other_type` pins the bare result only
   - a function converted *only in a getter*: its `static` local after a foreign call (`A/p/b28_static_escape.c`, `check`) and recursion through it (`A/p/n1b_recursion.c`, `function_pointer_recursion`); Q2 pins both for the clause, not for the getter
   - `h->cb` read unguarded over a nullable predicate (`A/p/d7_nullable_unguarded.c`, `null-dereference`); only the self-test has it

## Notes
4. In C, a getter (or predicate) written `CERASTES_PURE` without `static` that names a `static` function: gcc warns by default ("'good' is static but used in inline function 'g' which is not static"), which is an error under -Werror, and cerastes prints the front end's #1031-D for it. C forbids it in an inline definition. No soundness content (the drafts name non-`static` functions). The page should say: write the getter `static` too.
5. `id(gc(h) == NULL)` in a `check` (`A/p/b36_app_in_app_arg.c`) is refused with check.cpp's text, at the right C line, exit 2. The interface notes call that a missing text of the encoder.
6. A caller knows a folded instance's getter only by its `ensures` (il-analyst's remark): `check(g(h) == 1)` over a clause that gives it fails until `unfold`/`fold` (`a18`, `a20`, `b19`). A false alarm; worth the sentence on the page.
7. Older, reproduced on the base, not from this diff: a `?:` with an omitted middle operand in an annotation is refused without a file or line (invariant 7; `A/p/el_int.c`); the lint refuses a getter with a second `requires` (`slot(h) && h != NULL`) applied in a contract, though the program is right (`A/older/w5int.c`), so such a program cannot be a test today; an unread `pure` body may store through its parameter (`A/older/m9base.c`).
8. edg-backend's point 9 (a name compared inside `cerastes_seq_concat`, `_take`, `_drop`, `_at`): leave it refused. It is pinned (`_reject_seq_concat`).

## What was attacked
1. **Value identity: sound.** 48 random programs through Silicon (`fuzz.py`: 2 to 3 holders, setters, exchange, swap, copy, aliasing, loops that keep or lose the callback, unfold/fold, six getters), each with one false check at the end by simulation: **48 of 48 false checks reported, none verified**. The simulation agrees with gcc and clang on 60 programs. In 24 of the 48 a true check was also reported (information the loops or contracts do not give): so for those programs the false check says less.
   By hand, all fail as they must: a callee, a loop or an early exit that changes the callback without saying so, with `cerastes_old_value` and without; `cb` assigned after or before the `ensures`; `g(p) == g(q)` unrelated; `!= inc` over an unknown value and over a value from another file; an object freed and allocated again; a wrong swap; an alias; a list (`n4b`). Their right twins verify (`u1`, `b12`, `n4`, `p39`).
2. **Definedness: sound.** The default 0 never stood for "no callback": without the instance (`check`, `requires`, `ensures`, after an unfold, after a free, another object's instance, a null pointer whose instance is not folded) each is `permission` (`d1`, `d4`, `b1` to `b5`, `b7`, `nul1`). Where the getter's own `requires` fails under a guard it is `precondition` (`w4`, `w6`, `z1` to `z4`). A guarded instance and an invariant without the instance are refused by the encoder. An unwritten member is `uninitialized` at the fold (`d8`).
3. **K: closed.** Refused in both modes: K2 or the plain type for a K1 member; both arm orders and a null arm beside K2; every redeclaration (before, after, through a pointer typedef, unused); an application against a K2 value, parameter, `const` local or result; C++ `auto`, references, templates. `decltype(holder::cb)` gives K1 and is judged as K1.
4. **The designator.** A function named only in a getter is proved against K at the getter's line, also when the getter is met only through a value clause of a nested predicate (`x1`, `x2`, `i1`, `a25`, `r3`, `r4`, `r6`); it is escaped (`b28` fails, its control `b29` without the getter verifies); recursion is refused. Its contract, first read while the getter is being read, is emitted whole whichever stands first (`r1`, `r2`: the same clauses). Getters and contracts that name each other are read once and right (`x7`, `x7b`, `r7`, `r7b`, `r8`: `function-type`).
   The scan: 9 bodies; only the compared name is exempt. An unread `pure` body that compares with a function does not escape it (`b30`), and hands nothing out.
5. **The `ensures`: proved, not assumed.** `r != NULL` and `r == NULL` without the clause, over a nullable predicate, in a getter that nothing uses, and with the caller before the getter's body: `postcondition` at the getter each time (`d9` to `d11`, `e1`, `e2`, `b27`). An infeasible `requires` makes the getter's proof vacuous, but every application owes that `requires` (`e3`, `z1` to `z4`).
6. **Other spellings.** About 150 forms in C23 and C++20 (`gen2.py`, `gen3.py`, `gen5.py` to `gen10.py`): casts, comma, `*&`, `?:`, `_Generic`, statement expressions, `!`, `!!`, `&&`, `bool(...)`, `static_cast`, `sizeof`, `typeof`, sequences, ghost code, measures, lemmas, quantifiers, the direct form, type contracts, declared-only functions. Nothing of item 24's refused list came through, and no refusal ended in exit 3.
   Accepted beyond the obvious, all harmless: a null constant of another function type as an arm (`k10`), `bool{g(h) != nullptr}`, and `cerastes_seq_of(int, g(h) == NULL)` in a `check` (an integer; its false twin fails, `n6`).
7. **Vacuity.** `CERASTES_CHECK(1 == 2)` at the end of the bodies of the 10 positive tests of Q3 that stood there at the time and of the page example, each in its modes: 81 of 81 reported. `_is_null.c` was added later and not probed.
   Natively, the six of these files with a `main`, the `bool` test and `b12`, with the checks turned on: no check is false (gcc and clang, both languages).

**Reproduced claims.** Self-test of cq3: 5348 cases, 1662 rejection cases, 0 problems. Corpus, base against cq3 without Silicon, 4362 programs with a specification function or a function pointer, one mode each: text, Viper and map identical but for the 4 approved flips and the 4 reworded messages. The lint: clean on the two positive files I gave it; 14 hand mutations of the getter's text (default, `ensures`, value, number, range or clause in `__wf`, guard, an `assume`) are all refused.

## Not done
- The lint suites (`test_lint_*`), `lint_mutate.py`; Silicon over the `sq_get_*` self-test cases; the second mode of the corpus differential; edg-backend's 32166-file claim as such.
- Most hand-written probes and 40 of the 48 random programs ran through Silicon in C23 only; every hand-written one was emitted in both modes where the language allows it.
- I did not run `test-mutator/Q3`'s negative tests against their `expect:` lines (test-mutator-b's logs: 9 failures in run-cq3-2, corrected, and run-cq3-3 green with 26 of 26).
- Programs of several files that share a getter in a header: not run. By reading, an instance in the contract of a function without a body is refused (`s7`), so audit Q1/Q2's item 2 gets no new way through a getter [I].

## Runs
228 verifier runs through memrun, at most 4 at a time (56 exit 0, 165 exit 1, 7 exit 3: the programs of item 2), none at the memory limit, none timed out; about 800 emissions without Silicon beside the differential. No process left. Scripts, probes and outputs: A (`gen*.py`, `fuzz.py`, `lm.py`, `mv.sh`, `p/`, `fz/`, `out/`, `run1.log` to `run5.log`).
