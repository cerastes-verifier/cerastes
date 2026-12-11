# Auditor report 4 (M4.5f3 session 2): Audit P, the VeriFast ports `reverse.c` and `sum_full.c`

Worktree: /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3. [R] = reproduced by me; [I] = inferred from reading.

## Verdict

**No blocking finding. Three should-fix (all in the ports' headers; one of them is also a design choice to confirm), six notes.**
Both ports hold every function of the originals, and every `requires`/`ensures` is as strong as VeriFast's, with one
stated exception: `sum_full.c` strengthens `stack_push` (and the predicate `nodes`) with a length bound. That bound is
documented, but it is not forced: a variant that bounds only the two sum functions verifies (S3). The "not needed" claim
for the two lemmas of `reverse.c` is true of the file as written; "not left out" is not (S2).

## What I reproduced, and what I did not

Reproduced [R]:
- VeriFast's originals: `~/Documents/verifast` is at `0fb63506a51c`; the quotes in `internal/pending/m4.5f3/planning/ports.md`
  §1.1 and §1.2 are identical to `tutorial_solutions/reverse.c` and `sum_full.c` (diff, CRLF aside); 170 and 141 lines,
  `wc -l` 169 and 140; `testsuite.mysh` lines 452 and 449 are as the headers say.
- Build identity: `build/cerastes` and `build/cerastes-fe` have the sha256 of `build/m4.5f3/s2/frozen/b3/` (c4c6acb6..., 8464cc95...).
- Pre-registration order: the 14 files are dated 21:34 to 21:35 local, the run's Viper 22:03 local (03:03 UTC); `run1.out` reads
  "40 passed, 0 failed, 0 skipped".
- **Verifier run 1 of 2:** `build/cerastes verify tests/memory/verifast/reverse.c --std=c23`: "verified (9 functions ...)",
  exit 0, 14 s, empty stderr; its Viper is byte-identical to the author's (`build/vpr/tests/memory/verifast/reverse.c.c23.vpr`).
  That Viper has no lemma method and no written step in `f_stack_reverse__8`, no `inhale`/`assume`, and only the four tagged prelude axioms.
- **Verifier run 2 of 2:** the probe `build/m4.5f3/s2/audit-p/sum_full_alt.c` (S3): "verified (10 functions ...)", exit 0, 12 s, empty stderr.
- Line maps: checked mechanically (`build/m4.5f3/s2/audit-p/linemap.py`, `linemap2.py`): every non-blank port line is mapped or
  listed, every VeriFast line is mapped or listed, no line is in both, and both "no counterpart" lists equal the computed sets.
  Each pair read side by side: all right (conventions: N3).
- Twins: each differs from its port by exactly the one edit its header names (diff of the bodies), and each `expect:` line
  number is the statement the header names (table below). Every file the headers cite exists.
- Every VeriFast line number cited in both Adaptation and Left out paragraphs is right.

Not reproduced:
- The 12 twins, `sum_full.c` as written, the C++20 mode and the native compiles: I had two verifier runs. They rest on the
  author's `run1.out` and on the harness rule that the error multiset must match exactly (tests/README.md lines 71 to 74, 295).
- VeriFast was not run (the headers say the same); that `-disable_overflow_check` changes nothing for `reverse.c` is [I].
- The front end's #550-D warning that motivates `if (head != NULL) { abort(); }`: [I], from the author's scratch.

## Contracts, function by function

`reverse.c` (all [I] by reading, against the emitted contracts [R]):
| function | VeriFast | port | verdict |
|---|---|---|---|
| `create_stack` | `ensures stack(result, ints_nil)` | `stack(r) && stack_values(r) == empty` (L47) | equal |
| `stack_push` | `stack(stack, ?values)` / `stack(stack, ints_cons(value, values))` | `stack(s)` / `stack_values(s) == concat(of(value), old)` (L60, L61) | equal |
| `stack_pop` | `values != ints_nil` / `ints_tail(values)`, `result == ints_head(values)` | `0 < len` / `drop(old, 1)`, `r == at(old, 0)` (L76, L77) | equal |
| `stack_reverse` | `stack(stack, ints_reverse(values))` | `stack_values(s) == seq_reverse(old)` (L97); `seq_reverse` (L92) is `ints_reverse` | equal |
| `stack_dispose` | `requires stack(stack, ints_nil)` | `stack(s) && stack_values(s) == empty` (L119) | equal; the `check` at L124 carries what VeriFast's `open nodes(_, _)` proves |
| `main` | two asserts | two `CERASTES_CHECK` (L137, L139), leak rows at the end | equal |
The predicates and getters are VeriFast's `nodes` and `stack`: the emitted `P_nodes__1` holds both fields, their
definedness and the block token [R], so `cerastes_owns_block(n)` does carry `next |-> _` and `value |-> _`.

`sum_full.c`:
| function | port against VeriFast | verdict |
|---|---|---|
| `create_stack`, `stack_pop`, `stack_dispose`, `main` | as in `reverse.c`; `main` has VeriFast's three asserts plus two extra checks (L143, L144), which are obligations, not assumptions | equal, over the bounded predicate |
| `nodes_get_sum`, `stack_get_sum` | `nodes(n) && node_values(n) == old && r == seq_sum(node_values(n))` (L69, L85); the result type is `long long` | equal on every list the predicate admits: there `seq_sum` is the exact sum, the guard `INT_MAX < len` is never taken |
| `stack_push` | `requires` gains `cerastes_seq_len(stack_values(s)) < INT_MAX` (L95) | **stronger precondition than VeriFast's**, stated in Adaptation (2); see S3 |
| predicate `nodes` | gains `cerastes_seq_len(node_values(n->next)) < INT_MAX` (L33) | stronger than VeriFast's, stated; see S3 |

## Should fix

**S1. `sum_full.c`: two code changes are missing from the Adaptation paragraph.**
/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3/tests/memory/verifast/sum_full.c:75 (`struct node *next = n->next;`) and :88
(`struct node *head = s->head;`) replace VeriFast's `nodes_get_sum(node->next)` (72) and `nodes_get_sum(stack->head)` (84).
Only the line map's "no VeriFast line" list shows them [R: no mention in line 6]. The pre-registration line (L4, item (b))
even says `nodes_get_sum` is "written as VeriFast has it" with `nodes_get_sum(next)`. The sibling `verifast/sum.c` records
the same change and its reason in its Adaptation (8) ("an argument that is not a variable is refused"). Add the sentence.

**S2. `reverse.c`, `Left out:` (L7): "not needed, not left out" is half true.**
- "Not needed": true of the file as written [R: run 1]. `stack_reverse` (L95 to L116) has no lemma, no lemma call and no
  written step in their place, and verifies.
- "Not left out": false to the file. Both lemmas (VeriFast 91 to 111) and both calls (130, 141) are absent, and the header's
  own line map lists them as having no counterpart. VeriFast proves `ints_append(v, ints_nil) == v` and associativity by
  induction over its own fixpoint; the port states and proves neither. It takes both from Silicon's built-in sequence
  theory, which is trusted. That follows from record 0074's choice of `cerastes_seq_concat` as a prelude operation, and is
  acceptable, but the line should say it: left out; what they prove is taken from the sequence axioms, not proved here.
- The same line still reads "the first run confirms or corrects this", after the run. If frozen pre-registration text is the
  convention (as in `sum.c`), that belongs in L4, not in `Left out:`.

**S3. `sum_full.c`: the stronger `stack_push` precondition and the predicate's length clause are a choice, not a necessity.**
Adaptation (2) (L6) justifies the clause at L33 and the bound at L95 by the `long long` sums. Probe
/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3/build/m4.5f3/s2/audit-p/sum_full_alt.c makes four edits: `nodes` without the clause (VeriFast's body), `stack_push`
with `requires stack(s)` only (VeriFast's contract), and `<= INT_MAX` on the length in the `requires` of `nodes_get_sum`
and `stack_get_sum`. It verifies in C23 [R: run 2], with `main`'s checks intact and no `inhale`/`assume` in its Viper.
- With the port as written, the predicate and `stack_push` differ from VeriFast's, and every function is restricted through the predicate.
- With the variant, only the two sum functions differ, and those are the two whose type already changed.
- Not determined: the variant in C++20 and the twins it would need (`sum_full_push_no_bound` would go; a twin for a sum
  function without its bound would replace it). One harness run of the variant settles the first.
- Decision for the orchestrator or owner: keep the port (it matches `sum.c` and question 550) and say in Adaptation (2) and
  in `negative/sum_full_push_no_bound.c` L4 ("the port's price for the `long long` sums") that the bound could stand on the
  sum functions instead; or move the bound. Either way the port does not claim more than it proves; as written it proves
  `stack_push` for fewer stacks than VeriFast does, where it need not.

## Notes

- **N1. Off by one in the wording, `sum_full.c` L6.** Adaptation (2) says the clause "keeps every list shorter than
  `INT_MAX`" and (4) says "every list is shorter than `INT_MAX`". The clause bounds the tail, so a held list has at most
  `INT_MAX` elements, and exactly `INT_MAX` is admitted. The conclusions stand: the guard `INT_MAX < len` is never taken and
  `INT_MAX * INT_MAX` fits `long long` [I].
- **N2. `negative/sum_full_main_no_steps.c` pins a prover limit, not a defect.** Its program is VeriFast's `main`, which is
  correct; the `check` at L140 fails because Silicon does not unfold `seq_sum` on the pushed term. The header says so, and it
  fails for the cause it names. It should not count as must-fail evidence for a rule (invariant 2), and it will flip if
  Silicon's unfolding changes.
- **N3. Line-map conventions differ from `sum.c`.** Added lines are mapped to a neighbouring VeriFast line that does not
  hold them: `reverse.c` 104 : 131 and 90 : 113 (the two `CERASTES_DECREASES`), 122 : 152, 124 : 153; `sum_full.c` 70 : 67,
  62 : 56, 61 : 56, 128 : 121, 130 : 122. `sum.c` lists its added `CERASTES_DECREASES` lines under "no VeriFast line".
  Also `reverse.c` 32 : 31 could name VeriFast 34 (the points-to and `malloc_block` line is what `cerastes_owns_block`
  holds); 34 is listed as "no counterpart", with a reason. Cosmetic.
- **N4. `reverse.c` Adaptation (2)** says the port "checks one thing more than VeriFast" and, in the same sentence, that
  VeriFast states it too. The second half is the true one: the `_at` and `_drop` rows are discharged by the `requires` that
  mirrors `values != ints_nil`.
- **N5. Instance order in the invariant.** `reverse.c` L103 has `nodes(n) && nodes(m)`; VeriFast has `nodes(m, ..) &*&
  nodes(n, ..)`. Adaptation (7) quotes both accurately without naming the swap. It is immaterial: record 0074 item 10's
  pair row holds at the entry and the back edge in either order [I].
- **N6. Twins and causes.** All 12 fail for the one cause named [R for the single edit and the line; the verdicts are the
  author's run]:

| twin | expect | the line is |
|---|---|---|
| `reverse_dispose_nonempty.c` | check @ L121 | `CERASTES_CHECK(head == NULL);` |
| `reverse_invariant_swapped.c` | invariant-preserved @ L100 | the `CERASTES_INVARIANT` |
| `reverse_main_wrong_check.c` | check @ L134 | `CERASTES_CHECK(result1 == 10);` |
| `reverse_measure_grows.c` | termination @ L101 | the loop's `CERASTES_DECREASES` |
| `reverse_not_reversed.c` | postcondition @ L113 | closing brace of `stack_reverse` |
| `reverse_push_wrong_value.c` | postcondition @ L70 | closing brace of `stack_push` |
| `sum_full_get_sum_wrong_add.c` | postcondition @ L77 | `return result;` |
| `sum_full_main_missing_pop.c` | precondition @ L147 | `stack_dispose(s);` |
| `sum_full_main_no_steps.c` | check @ L140 | `CERASTES_CHECK(sum == 30);` (N2) |
| `sum_full_main_third_pop.c` | precondition @ L147 | the third `stack_pop(s);` |
| `sum_full_push_no_bound.c` | fold @ L103 | `CERASTES_FOLD(nodes(n));` |
| `sum_full_seq_sum_no_len_guard.c` | overflow @ L61 | the `return` of `seq_sum` |

  The eleven others are true defects [I]: the swapped invariant is false after one iteration for `[1, 2]`; the unguarded
  `seq_sum` does overflow `long long` for a long enough sequence. No twin mutates the body of `stack_get_sum`,
  `create_stack` or (among `reverse_*`) `stack_pop`; the author lists the rows without a twin, and Part B's twins cover those rules.

## Housekeeping

Two verifier runs used, both finished; no process of mine is left. No `run_tests.py` verifier run was listed at either
start (another agent's `run_tests.py --check-headers` and a `viper_mutate.py` were running in the session). I wrote only
under `build/m4.5f3/s2/audit-p/` (two scripts, the probe, the two runs' output and Viper) and this file. The `advisor` tool was not called.
