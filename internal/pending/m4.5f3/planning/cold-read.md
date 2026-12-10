# M4.5f3 planning: the first cold read of the plan's draft (2026-12-10)

A fresh Plan agent's attack (Opus) on the FIRST draft (before the owner brought the fork work into the row), kept verbatim below this line. Its items were taken: B1 and B2 are record item 10 and Flip F3; B3 is item 5 (total prelude functions); B4 is items 2 and 6; S1 is item 17; S2 was probed at the planning (`syntax.md`); S3 to S7 and the notes are in the plan's parts. Item and line numbers below are the first draft's, not the approved plan's: the plan cites this file's S3 and its note 8 by those labels.

---

# Cold read of the M4.5f3 draft plan: 4 blocking, 7 should-fix, 9 notes

I read the draft's §0 to §10 (the close-out section skipped) against the repository at `.claude/worktrees/m4.5f5`, the cited records, the spike reports and `cand_b.h`/`cand_b.c`. Nothing was built or run, so every claim below comes from code or text I read.

## BLOCKING

**B1. Item 9's null fold breaks R and does not lift the pin it targets.** Item 9 (draft l.165-169) copies record 0073 item 6's "second instance's null fold" (`if (b == null) { fold acc(P(null), write) }`) to user predicates.
- **Evidence.**
  - That fold is harmless only because the leak row of a predicate cerastes writes exempts null: `src/vir/lower.cpp:22289-22296` (`if (pf.list_predicate)`, `exempt = x == null`, "a null instance holds nothing").
  - A user predicate's leak row has no such exemption. It is `forperm x [P(x)] :: x == a ...` over the `ensures` instances, or nothing at all. Record 0070 item 7 also says "A null instance held at a function's end is reported".
  - In R's `stack_reverse`, the user holds `nodes(n)` (n may be null) and folds `nodes(m)` with `m = NULL`. The extra fold makes one more `P(null)`, the entry exhale takes two, and one stays in the frame.
  - After the loop the user unfolds `nodes(n)` once. The `ensures` holds only `stack(s)`, so the stray `P(null)` is reported as `leak` at the function's end.
  - `tests/memory/negative/pred_loop_pair_two_nulls.c` (`nodes_nil()` twice, both unfolded after the loop, no `ensures`) would go from `permission @ L60` to a `leak`, not to verified.
  - Dropping the fold instead fails the other way. In `pred_loop_pair_back_edge.c`, on the path `a == null`, `c = a` leaves one held `P(null)` against two named in the invariant. The per-instance held rows pass (one is held), and Viper's own exhale fails: an unmapped error, exit 3.
  - S60 (c) (l.269) tests "both null, `assert false`, `a == b` not null". It has no user `fold`, no end-of-function leak row and no one-held case, so it cannot see either failure.
- **Smallest fix.**
  - For user predicates, write no null fold.
  - Count the held row: `perm(P(b)) >= (a == b ? 2 : 1)`-style, category `permission`, at entry and at the back edge.
  - S60 (c) gains R's exact shape (a user `fold nodes(m)` with `m = NULL`, an `ensures` without `nodes`, the end leak row) and the one-held twin.

**B2. F3 is false: an existing pin flips.** The draft says "the planning's search found no pin of exactly two instances in a loop invariant" (l.113-115).
- **Evidence.**
  - `tests/memory/negative/pred_loop_pair_two_nulls.c` is exactly that pin: `// expect: error permission @ L60`, invariant `nodes(a) && nodes(b)`, both null. Its comment reads "PINNED FALSE ALARM, a later row may accept it and re-expect this test (owner decision)".
  - Handoff §4 pre-approves re-expecting "exactly the rejection pins its plan lists (its Flips), and no others". The draft's blanket "a pin found is retired" is not a list, so Part B hits the stop rule "any `expect:` line … that would change" (§9).
  - Item 9 also changes the Viper of `pred_loop_pair.c`, `pred_loop_pair_alias.c`, `pred_loop_pair_back_edge.c` (outcome at risk, see B1) and `pred_loop_back_edge_two_chunks_dropped.c`.
  - The text that goes stale: `internal/notes/m8.md:414` and `memory.adoc:2720-2722`.
- **Smallest fix.** Name `pred_loop_pair_two_nulls.c` in F3 with its new expectation (verified once B1's fix is in, or retired and replaced). List the other four with the outcome each must keep. Add m8.md:414 and the memory page to F1 or Part D.

**B3. Partial prelude functions break the prelude's totality rule, and with it every out-of-bounds twin.** Item 10 (l.176) gives `sq_at`, `sq_take` and `sq_drop` "item 5's bound as their `requires`".
- **Evidence.**
  - Every prelude function today is total so that Silicon's own checks never fire. `src/viper/prelude.cpp:117` says "the function is total and has no `requires`"; `c_div` (l.255) is `b == 0 ? 0 : …`; `c_udiv` (l.266) is `(a >= 0 && b > 0) ? … : 0`.
  - Applications of `pure` functions are written `(G ? pf(args) : d)` "so that Viper's own check … can never fail" (0062 item 7).
  - With a `requires`, Silicon checks the precondition itself wherever the operation appears: method contracts, loop invariants, function bodies, `unfolding`. That is an `application.precondition` beside each explicit row, which reaches the user as exit 3. Every must-fail twin of item 5 (Part A, l.302-303) then fails the harness.
  - In a predicate's value clause (item 7, l.159: "compare and measure sequences") there is no place for a row at all. Record 0070 item 1 holds only because a clause "holds no operation that has an obligation, so a predicate has no definition check".
  - §2 says the record changes only through P91, P92, S60 and the audits, so a failed test cannot amend it: it becomes a stop.
- **Smallest fix.**
  - Make the three total: `sq_at(s, i) = (0 <= i && i < |s|) ? s[i] : 0`, and `take`/`drop` keep Viper's clamp. Item 5's rows are then the only check, as for `c_div`.
  - Item 7 limits a value clause to `cerastes_seq_len(g(p->m))` and to `==`/`!=` of total sequence expressions. `_at`, `_take` and `_drop` there are refused.
  - Every prelude function prints its empty `decreases` line, per 0062 item 6's `termination.condition.false` finding.

**B4. The type-range invariant the encoder relies on is not guaranteed.** Item 2 says the length "carries no range fact", and item 4's element range is only as strong as its producers.
- **Evidence, element ranges.**
  - Today's encoder treats "an expression of type T holds a value of T" as true in several places:
    - fact (i) of 0062 item 8, assumed in every `__wf` (`lower.cpp:33521`);
    - unsigned `>>` is `c_shr` (`prelude.cpp:249`: `a \ 2^n`) and unsigned `<<` checks only the upper bound, "a >= 0 by type" (`lower.cpp:16788`);
    - unsigned `/` and `%`: "unsigned operands are non-negative" (`lower.cpp:16755`).
  - `cand_b.h` passes every operand through `...`: `cerastes_seq_op_(int, ...)` and `cerastes_seq_new_(int, ...)` at l.9-10, the `concat`/`take`/`drop`/`of` macros at l.17 and 20-22.
  - So all of these compile silently in both languages: `cerastes_seq_concat(seq_of_unsigned, seq_of_int)`, `cerastes_seq_of(int, ptr)`, `cerastes_seq_of(int, 1.5)`, `cerastes_seq_take(s, p)`.
  - The IL has no conversion to T, so "each `e_k` converted to T as an initializer is" (l.133) describes nothing that exists, and "of `s`'s type" (l.134) says nothing about `t`.
  - A concrete chain: a `cerastes_seq(unsigned)` holding -1, then `>> 0`, gives a negative `unsigned` value. Returned from a `pure` function with no conversion row, it gets fact (i) assumed in a `__wf` method, which is false, so that method's rows (division by zero, overflow) pass vacuously.
- **Evidence, lengths.**
  - `CERASTES_PURE size_t L(cerastes_seq(int) s) { return cerastes_seq_len(s); }` has no conversion row (size_t to size_t). Yet every `__wf` applying `L` assumes `L(t) <= SIZE_MAX`, and with an `ensures r == cerastes_seq_len(s)` that means `|t| <= SIZE_MAX`. That breaks 0062 item 9's argument that "the function's value is the C value".
  - Passing a length to a `size_t` parameter of a `pure` function or lemma meets 0062 item 7's parameter-range rows, which are `internal` (record l.270, l.322): exit 3, not a user row.
- **Smallest fix.**
  - Item 2 states that the reader types every `...` operand itself: both `concat` operands, both `?:` arms and both `==` sides of one `cerastes_seq(T)`; `i` and `n` integers; each `_of` element an integer converted to T with a `conversion` row. `check.cpp` backstops element-type equality at every sequence node.
  - Item 6 states that fact (i) is not written for a callee whose body or `ensures` reads a sequence, and that a length reaching a C-typed position (a `return`, an argument, a conversion) gets an explicit row.
  - Audit A's checklist gains "every place the encoder assumes or `internal`-asserts a type range", found by grep (`range_check(app`, "by type", the `// cerastes:result` tag).

## SHOULD-FIX

**S1. Getter applications at a ghost statement and in a lemma body are not built, yet the plan needs them.**
- `internal/notes/m8.md:417` keeps "an application or `cerastes_old_value` in a `check`" in M8, and a ghost statement is the same kind of statement position.
- Yet `cand_b.c:73` calls `CERASTES_GHOST(seq_sum_append(…, node_values(n->next)))`; Part L's tests include "a lemma over a predicate that relates two getters"; item 12 says a lemma body "may apply … getters"; and S60 (b)'s fallback "states it by a lemma" needs exactly this.
- **Fix:** either build it, with the `check` form's framing row `perm(P(a)) > none` and a named consumer, or limit lemma arguments and bodies to sequences and integers. Change S60 (b)'s fallback to "explicit length `requires` as an adaptation, or the function pinned under 'Left out'".

**S2. The ports' C forms are never run through today's reader before Part P.** S60 is hand-written Viper, so it cannot see reader rules.
- `stack_reverse` needs `cerastes_old_value(stack_values(s))` in a predicate loop's invariant whose instances are over the locals `n` and `m`, after `CERASTES_UNFOLD(stack(s))`. Record 0070 item 11 requires every pointer variable used in the loop, invariants included, to be an invariant instance's argument, and `s` is not.
- No test has this shape: `tests/memory/pred_loop_old_value.c` is an ordinary loop, and popn's loop holds `stack(s)`.
- `cand_b.c:37-38` applies `cerastes_old_value(node_values(n))` while the loop assigns `n`, which record 0070 item 9 refuses.
- For S, three reader limits bite:
  - no fact (ii) for getters in `__wf` (`lower.cpp:33534`);
  - a getter `ensures` may only compare `r` with constants (0070 item 8), so a sequence getter cannot state `cerastes_seq_len(r) <= K`;
  - `(long long)INT_MAX * cerastes_seq_len(s)` is unsigned arithmetic in C (long long times size_t).
- **Fix:** add a Step-0 reader probe on today's build with integer getters (`nodes_count`) of `stack_reverse`'s and `nodes_get_sum`'s exact contracts and invariants, with an outcome table in §2. If the probe is refused, item 8 amends 0070 item 11 so that a variable used only under `cerastes_old_value` is exempt, with R as the consumer.

**S3. Item 12's lemma rules are too loose.**
- It omits record 0062 item 3's function rules: not a member, template, instance, lambda, variadic (operands would pass through `...`), `constexpr` or `consteval`.
- It does not require the lemma to be defined in a verified file. A lemma in a header used only through its contract is an axiom (0013 item 5's trusted path).
- Part L names neither the checks in `annotation_checks.cpp` nor the name lists:
  - `check_attribute` returns early for `Annot::none` (l.1163-1167);
  - a `check_ghost` is needed beside `check_fold` (l.1245);
  - `is_protected_macro_name` (l.1658) needs `ghost`, `lemma`, `seq`, `cerastes_seq*` and `cerastes_seq_tag_`;
  - `is_spec_function_name` (`il_query.cpp:~60`) needs `cerastes_seq_*_`.
- It does not say whether a lemma may take a `cerastes::seq<T>` parameter (item 11 says only items 1 to 9 hold for the class).

**S4. Item 11's identification rule admits user specializations.** "An instance of the template that `<cerastes.h>` declares" (l.192) also admits an explicit or partial specialization written by reopening `namespace cerastes`, with the user's own members (`int size()`, `operator==(long)`).
- **Fix:** only implicit instantiations of the primary template count; each routine must be the instantiation of the header's own member; a member with a body is refused.
- P92's table also needs: `f(NULL)`, `f(nullptr)`, `f(0)`, `f({})`, `f({1, 2})`, and `s == nullptr` with mixed spellings. A non-`explicit` element constructor makes `f(NULL)` mean `of(0)`. Make that constructor `explicit` and refuse a null pointer reaching the converting constructor.

**S5. The test budget has gaps, and "No other run" (l.420) forbids filling them.**
- `scripts/test_run_tests.py` is missing, though it is needed for Part A's header self-test case and for Part M's harness tables and their samples.
- `CERASTES_TOKEN_CORPUS=… test_viper_tokens.py AllowListTests.test_the_corpus_of_the_table` is missing. An allow-list entry nothing uses fails the full check, and it should run before Commit 1, which adds four tokens.
- Part X's name-mapped `vprdiff` is not listed either.

**S6. Ownership gaps.**
- `tests/viper-smoke/` is written by the second il-analyst (l.263, l.398) but belongs to the test-mutator (l.399).
- `internal/il-inventory.md` (edg-backend's) has no writer for P92's facts.
- Part M's regenerated maps under `scripts/testdata/predicates/` and `probes/` (F2) are the lint-owner's but appear in no task.
- The second il-analyst's verifier-run share is absent from §0's shares.

**S7. Session 1 is over-packed, and no overflow is agreed for it.**
- By the hour marks (l.275-276) and Audit A's 90 minutes, A2, A3, the lint work, about 60 tests and the proofs must all fit between hour 6 and hour 8. That is the row's largest part in two hours.
- The model plan's session 1 was Step 0 and Part A alone.
- **Fix:** if Commit 1 is not cut by hour 10, session 2 opens with Part A's audit. Put Part D (the C spelling, the tutorial) before Part X, and make Part X, which carries its own page section, the pre-agreed overflow. Ports first, then M4.6's input, stays the critical path.
- If S60 (b) moves `sum_full.c` to Commit 4, Audit P's 30 minutes move with it.

## NOTE

1. **Item 17 cannot hide an error.** The new row maps to an error, never to silence. But its text ("not held") misdescribes `P3_both_swapped.c`, where the measure is open at every call and the real cause is an argument that is not nested. A loop's `decreases P(n)` with the same reason stays unmapped.
2. **"Each one line" is impossible.** Token check (f) (record 0067 item 17) allows one start per line, so each prelude function must span several lines.
3. **`cand_b.h:12` returns `unsigned long`, not `size_t`.** The header includes no other header, so use `__typeof__(sizeof 0)`.
4. **`cerastes_seq_at` expands to an lvalue `*(T const *)…`.** `&cerastes_seq_at(s, i)` and `cerastes_old(cerastes_seq_at(s, 0))` compile natively; add them to P91's table as refusals.
5. **Consumer rule.**
   - The class members with no C counterpart (`last`, `subseq`, `front`, `back`, `empty`) have no consumer beyond "573".
   - Lemmas with instances and with `fold`/`unfold` in their bodies serve neither port nor M4.6. They are the largest part of Audit L's surface; consider moving them to M8.
6. **The class needs C++20.** Guard it with `__cplusplus >= 202002L` so that `<cerastes.h>` still compiles in older modes.
7. **Record 0074 should state why `==` may be read as sequence equality.** No sequence expression is ever evaluated natively: annotations are erased, and pure functions and lemmas are inline and never called. That is why reading `==` on a function-pointer type as extensional equality is sound. M4.7's notes should keep the tag shape apart from real function pointers.
8. **Registries for the two new tags.** `sequence` and `lemma` need lines in `diagnostics.def` and a rejected test each (`tag_coverage_problems`, `test_run_tests.py:17621`). Item 17 needs entries in `silicon_output.cpp` (`kErrorKinds`, `kReasons`), `run_tests.py` (`_VIPER_ERRORS`, `_VIPER_REASONS`, l.979 and l.1021) with a pin in viper-smoke, `KIND_IDS` (`lint_viper.py:390`) and `report.cpp:185-191`. No category changes, so `DRIVER_CATEGORIES` and its three copies are untouched.
9. **Nothing else in existing tests moves.** No test or page uses `cerastes::ghost`, `cerastes::lemma`, `cerastes_seq` or `#define seq|ghost|lemma`. `tests/scalar/comma_value.c`'s global `seq` does not clash with `cerastes::seq`.

## Size

Four sessions, likely five, is credible against past rows:
- M4.5f5 took four, with Step 0 and Part A alone filling session 1.
- M4.5f2 took two of the four planned.
- M4.5f1 took two.
- M4.5e1d, which added a function kind plus a VIR kind, landed in one long session with four audit rounds.

Part A is the most likely to overrun, then session 4 (Part X plus Part D). The cheapest honest re-order is S7's.

## The three things I would change first

1. **Item 9 (B1, B2):** no null fold for user predicates and a counted held row; S60 (c) run on R's real shape; `pred_loop_pair_two_nulls.c` and its siblings named in F3.
2. **Prelude totality and the type-range invariant (B3, B4):** total `sq_*` wrappers; `_at`/`_take`/`_drop` refused in value clauses; every `...` operand typed by the reader and backstopped by `check.cpp`; fact (i) narrowed so lengths never reach it.
3. **A Step-0 probe of the ports' C forms on today's reader (S1, S2):** `stack_reverse`'s invariant, `nodes_get_sum`'s bounds and a getter argument at a ghost statement, with outcome rows added to §2's tables.

### Critical Files for Implementation
- /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f5/src/vir/lower.cpp
- /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f5/src/viper/prelude.cpp
- /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f5/src/backend/annotation_checks.cpp
- /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f5/tests/memory/negative/pred_loop_pair_two_nulls.c
- /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f5/internal/decisions/0070-recursive-predicates.md
