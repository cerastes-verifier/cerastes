# M4.5f1 planning: the cold read of the plan's draft (2026-12-05)

A read-only survey by an Explore or Plan agent of the planning session of M4.5f1, saved verbatim (the agent's final report). Claims tagged [read] were read by the agent at the cited lines; [inferred] ones were not run.
Its findings were taken into `.claude/plans/m4-5f1-predicates.md` before approval; where this report and the plan differ, the plan is later. It cites the DRAFT's line numbers and items (the draft still had value clauses and a `fold` category: question 548 cut them).

I found three blocking items and about a dozen that should be fixed. Rule 2b, the leak row through a predicate, holds up: the per-predicate row stands wherever the token leak row stands, which is after the end label at `src/vir/lower.cpp:20728-20737` (skipped only for `noreturn`, where the program ends) and at the back edge at `:25838-25850`. `break`, `goto` and `return` all reach the end row, and the `ensures` arguments are formals, so they keep their entry values.

## Blocking

**B1. Instances escape record 0047 item 4's same-pointer refusals, so a wrong program can verify.** (§2 item 2 "NOT an `AtomKind`"; item 4 "(a bodiless function's too)", plan:129-134.)
- Today `src/vir/check.cpp:2250-2297` refuses, for `owns_block` sites only:
  - the same atom twice in one clause list;
  - `owns_block` beside `owns`, `reads` or `live` of the same pointer;
  - an `ensures` block on a parameter of a bodiless function with none in its `requires`.
- An instance is not an `AtomSite`, so none of these checks see it.
- With item 5's `a != null ==> acc(lv, write)` beside the instance, each of these inhales more than `write` on `lv`, which is infeasible:
  - `cell(r) && cerastes_owns_block(r)` (or `owns`, `reads`, `live` on the same pointer);
  - `cell(r) && cell(r)`;
  - `pair(r, r)`;
  - a bodiless `void bless(struct cell *c) ensures cell(c)`, where the caller already holds part of `lv(c)` to pass `c`.
- In a bodiless `ensures`, every caller becomes vacuous after the call. Example: `struct cell *mk(void) CERASTES_ENSURES(r, r != NULL && cell(r) && cerastes_owns_block(r));` followed by `CERASTES_CHECK(0)` verifies.
- A bodiless `ensures bad(r)` whose predicate body is unsatisfiable has the same effect after an `unfold`.
- No consumer needs instances in bodiless contracts.
- Suggested rule: "An instance stands only in the contract of a function with a body in the unit (bodiless: `predicate`, M8). In one clause list, a pointer is the block argument of at most one instance, at most once in it, and no atom names it (written, or implied by a marker, `CERASTES_OWNING` or a result marker). `check.cpp` backstops this beside 0047 item 4."
- Also state that "unmarked" in plan:131-133 covers the result.

**B2. The getter is supposed to make the axiomatisation warning exit 3, but nothing makes that happen, and item 9's name is refused by the lint.** (plan:188-190, 192-193.)
- Both readers accept the warning for any `pf_<name>__<id>`: `src/driver/silicon_output.cpp:203-204` and `scripts/run_tests.py:1117`.
- A getter is named that way (`lower.cpp:70`). No agent is assigned to narrow either reader, and the readers only see the function name.
- 0062 item 11's own argument excludes `unfolding`, so silently accepting the warning risks an arbitrary value in a getter's axiom.
- Item 9's `pf_unf_<n>` does not match `PF_NAME` (`scripts/lint_viper.py:308`, which requires `__<digits>`), so the 0062 item 12 G rule refuses it.
- Suggested fix: give getters their own name family (for example `pg_<name>__<id>` and `pg_unf__<n>`) that the warning regex does not match. Item 12 then lists that family and its `__wf` methods.

**B3. Session 1's full check will be red on the new category `fold`.** (plan:298 puts `fold` in `DRIVER_CATEGORIES`; plan:341-342 puts `error-messages.adoc` in Part C, which is session 2.)
- `scripts/check_doc_examples.py:107-116` (rule h) requires a `== fold` section with an example that expects `error fold`.
- `scripts/test_run_tests.py:12350` and `:15852-15860` pin the category set against record 0011 and `tests/README.md`.
- Fix: in Part A, add the page's `fold` section and `examples/error-messages/fold.c`, the `tests/README.md` row, record 0011's table row and the pinned-set test.

## Should fix

**S1. Fact (ii) for getters is assumed where the getter's precondition cannot hold.** (plan:185.)
- 0062 item 8 justifies fact (ii) by "where V holds, a heap satisfying the callee's full precondition exists". For a getter that is false: the precondition `acc(P(args), wildcard)` also requires P's value clauses and pure lines, which are not in `V`.
- So a getter `ensures` that follows from P's body becomes an unconditional `requires` of `f__wf`. That narrows the rows of the conjuncts before the instance.
- Fix: "for a getter, V also holds the value clauses and block pure lines of its `requires` instances, at the arguments."

**S2. cell.c as planned does not verify.**
- **`cell_get` needs `cerastes_old_value`.** With no keep fact (plan:185), `ensures result == cell_value(c)` ties `result` to the post state. Neither `cell_swap`'s `ensures` nor `main`'s `assert(tmp == 10)` (cell.c:81) then follows. §1 (plan:63) lists only `cell_inc` and `cell_swap`. Add `cell_get` with `result == cerastes_old_value(cell_value(c)) && cell_value(c) == result`.
- **The distinctness row (plan:137-138) fails in `main` at `cell_swap(c1, c2)`.** Nothing tells `main` that `c1 != NULL`. It also compares all arguments (`cell(c, 1)` and `cell(c, 2)` pass), covers only one predicate, and fires on value predicates.
  - Suggested wording: "per pair of block arguments a, b of instances in the list (any predicates): `a != null ==> a != b`; per block argument a and other atom pointer p of the callee: `lvloc(block_of(a)) != lvloc(block_of(p))`."
  - Otherwise Viper's own exhale fails (exit 3), and 0028 item 8's case split never sees the beside-liveness clauses.
- **The getter's own definition check** (plan:186-187) only promises range and flags. `c->x` also needs its null and bound rows. Say that the `__wf` assumes the instance body's pure lines and value clauses at the arguments.

**S3. Lane L.**
- Step 3 (plan:259-261) cannot pass as written: A5's repro, an inhale-exhale `[A, B]`, is a clean parse with clean leaves (`PInhaleExhaleExp`, `ParseAst.scala:1161`). Either add it to (e) or exclude A5 from step 3.
- (e) is a deny-list, but the default plugins (`SilFrontend.scala:127-132`) add `adt`, `derives` and `without` (`AdtPlugin.scala:44`; an ADT declaration is a domain with axioms, and the lint's `TOP_KEYWORDS` at `lint_viper.py:313` lacks `adt`), plus `refute`. Use an allow-list of the keywords the encoder writes.

**S4. Item 7's predicate `forperm` is refused by a G gate.** `BRACKET_ALLOWED_RE` (`lint_viper.py:269`, record 0067 item 15 (a)) admits only `forperm x: Ref [x.f]`. Item 12 must amend 0067 item 15 (a) explicitly, since a G rule is "never weakened" (0067 item 1). Add 0067 to the "Amends" line (plan:99). Item 12 should also list `perm(P_…(…))` in assert rows.

**S5. File ownership and audits.**
- Part R (plan:286) gives F2 to edg-backend and test-mutator. But `src/vir/check.cpp` (`:6080`, `:6713-6743`) and `src/viper/selftest_cases43.inc` belong to il-analyst (§6, plan:356), and A1 edits `check.cpp` at the same time.
- No auditor reads Part R's `src/` diff, which `plan.md:457-458` requires.
- S56 writes `tests/viper-smoke/…`, which is test-mutator's directory.

**S6. Test budget (§7) and full-check timing.**
- Runs the steps need that §7 does not list:
  - `test_run_tests.py` (Part A, the category);
  - `--update-golden` (F1);
  - both lint commands at L1 (step 3 needs them);
  - the timing measurement;
  - the auditors' probe runs.
- The full check starts "when Commit 1 lands or at hour 9" (plan:313). If L2 is still pending then, it is no longer after the last code change. Say that an uncommitted L2 is parked for session 2. Part A has no hour estimate.

**S7. Ambiguities that will be resolved wrongly.**
- **Sequencing (plan:142-146).**
  - Is the list of accepted contexts exhaustive (`if (cell_get(c) > 0)`)?
  - "The initializer of a local" contradicts "no write of a cell" when the local is address-taken.
  - Refusing argument reads such as `cell_set(g, 5)` as `unsequenced_calls` gives a wrong message, because those reads are sequenced before the call.
- **The loop refusal (plan:153-155):** which line (the loop's or the fold's) and which tag.
- **Item 9 "same contract and state" and item 10:** under `cerastes_old_value`, the guard and the framing row read the `requires` instances, and `result` may not be named.
- **Getter applications:** item 8's modes omit 0062 item 7's "`pure` body and contract" mode; reject it explicitly.
- **Getter applications in a `check`:** no consumer. `main`'s assert is on `tmp`.

## Notes

- **The token-check tool.**
  - Columns count a tab as one character, so either refuse tabs in code or compare with that rule.
  - Chained comparisons (`FastParser.scala:570-572`) insert a `NoPosition` `&&` and deep-copy the middle operand, so the self-check must skip and deduplicate those leaves. I found no chains in `tests/**/*.vpr`.
  - `keywords` is a `lazy val` (`FastParser.scala:375`) and plugins change the global `ParserExtension`, so run `beforeParse` before the first parse, once per JVM.
  - (c) covers word tokens only. Symbol runs (`<==>` contains `==>`) are for AL1.
  - LT(1)'s Scala-compiler route is a new pin, so record 0001 changes in the same commit.
- **Smaller points.**
  - S56 (a') does not say where the liveness cell lives; it would change items 3 to 5.
  - Folding `pair(c, c)` ends in `fold.failed` (internal).
  - The predicate's own `predicate.not.wellformed` (for `/` and `%`) has no map entry.
- **Consumer rule.**
  - Value clauses and the `fold` category rest only on the Annotations page's `in_range`, which is not one of `plan.md:170`'s five consumer kinds; `cell(c)` has no value clause.
  - Block predicates with several parameters (S56 (b)'s two binders) have no consumer. The one-parameter fallback is the consumer-rule form.
- **Planning close.** Widen M4.5f2's scope sentence for the eight forms sent to it (`plan.md:468`), and check that `traps.md`'s section numbers match plan sections 1 to 8.

### Critical Files for Implementation
- /home/mborland/Documents/cerastes/cerastes/src/vir/check.cpp
- /home/mborland/Documents/cerastes/cerastes/src/vir/lower.cpp
- /home/mborland/Documents/cerastes/cerastes/src/driver/silicon_output.cpp
- /home/mborland/Documents/cerastes/cerastes/scripts/lint_viper.py
- /home/mborland/Documents/cerastes/cerastes/scripts/check_doc_examples.py
