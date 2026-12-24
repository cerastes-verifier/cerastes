# Cold read of `.claude/plans/s14-kept-walks.md` (2026-12-24)

**Verdict: no wrong program found that §2 lets verify. 2 blocking findings (the rule text cannot be built as written; both fail closed), 11 should-fix, 6 notes.**
Nothing was run. "Would fail" below is read from the emitted Viper, the records and the source. W = the s14 worktree.

## A. Soundness: what I tried, and what stops it
| Wrong program | Stopped by |
|---|---|
| `free(c)` of the last node after the walk, list promised back | item 7, "K1: the fold on demand over w_c ... with its rows": `permission` |
| `c->next = n` (a cycle) after the walk | the same fold needs `PL(n)`, which is lent: `permission` |
| `break` early, then `c->next = m` (the tail is lost) | `PL(old next)` stays held: the ordinary list row at the end |
| the list walked in an outer loop and dropped there | item 6, rows "at the back edge of every loop that encloses L" |
| entry at `h->next`, `h` never handed back | `w_h` is `h->next`; `h`'s token is outside the wand: today's token row |
| a stale `w_p` | written only by item 4; a step skipped after an advance leaves `W(w_p, w_h)`, which `G` does not match, and the wand row fails |
| an outer loop that never advances but walks inside | the `apply` gives an unknown snapshot, so no nested fact: `termination` |
| `CERASTES_KEEPS` with an unsatisfiable `when` | Silicon packages with an empty footprint (`MagicWandSupporter.packageWand`, `recordedBranches.isEmpty`), so the passed node fails the token row, and `G`'s WHEN row fails |
| a wrong or misread `then` | the clause is never assumed; only what `package` proved comes back |
The K1 row adds no failure to a correct program: it is the ordinary row at `x := w_h`, PROVIDED its exemption is that row's own expression (an `ensures` over a leaf uses a guarded snapshot, `lower.cpp:25234`). Say "the ordinary row's exemption with `w_h` for `x`".

**To run (each must fail; none is in the test list):**
```c
/* R1: termination at the outer loop */
void spin(struct node *h) CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h)) {
  CERASTES_INVARIANT(h == NULL || cerastes_owns_block(h))
  while (h != NULL) { struct node *n = h;
    CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
    while (n != NULL) { n = n->next; } } }
/* R2: b1_count.c's loop with CERASTES_KEEPS(nodes_count(n) < 0, cerastes_whole(nodes_count(n)) == 7): not verified */
/* R3: n1_rounds.c without its `ensures`: finding 3 (count the errors) */
/* R4: a6_append.c with `if (next == NULL || c->value == 0) break;`: leak (the lost tail) */
```

## Findings

**1. Blocking. Item 6, second bullet, contradicts the first for a kept walk inside a kept walk.** "At ... the back edge of every loop that encloses `L` ... per wand shape `assert forperm ... [W(a, b, e)] :: false`". If the enclosing loop is itself a kept walk over the same predicate, it holds its own `W(v1, w_h1)` of that shape at that back edge, as bullet 1 requires. So 1410's pin gets a false `leak` beside its `termination`, and a correct tree walk (outer `t = t->left`, inner over `t->right`) can never verify. `n2_pairs` did not show it: the tool writes no inner-loop rows at an enclosing back edge. *Fix:* "at the back edge of a loop that is itself a kept walk, bullet 1's row stands in place of `:: false` for its own shape".

**2. Blocking. Item 5: the step "before every jump that leaves the loop" is wrong for a `return` inside a loop nested in `L`.** There the state holds only the inner loop's invariant; the cursor's node and the wand are in the frame. K1's "fold on demand over `v` stands first" then fails (false `permission`):
```c
while (n != NULL) { int v = n->value;                       /* kept walk, usual invariant */
  for (int i = 0; i < k; i++) { if (v == i) return true; }  /* ordinary loop, integer invariant */
  n = n->next; }
```
A `return` in a kept walk inside a kept walk (folders and their items) has the same fault, and there the inner `G` must come before the outer step. `G` itself is fine: a return's rows stand in the landing (0038 item 7a, `lower.cpp:23530-23588`). *Fix:* "for a `return` that leaves loops nested in `L`, `L`'s fold on demand, step and `w_c := v` stand in the landing, after the give-backs of the walks inside `L` and before `L`'s own". Add the case to T-J and one positive test.

**3. Should fix. Item 6, K1 row, with a walk inside a loop: "one error" does not hold.** The enclosing loop assigns `w_h`, so after it, and on an iteration that skips `L`, `w_h` is arbitrary. For R3 the K1 row fails at the inner walk's brace, Silicon then assumes `w_h != h`, and the ordinary row fails too: two errors, the first at the wrong loop. The one-error measurement (`c1_dropfree`) is a walk in no loop. *Fix:* set `w_h`, `w_p`, `w_c` to `null` at the top of each enclosing loop's body, and write the K1 row at a function's end only for a walk that stands in no loop.

**4. Should fix, the one users meet first. Item 7: a second loop with the same cursor variable over the same list is refused.** `p = h; while (p != NULL) {...} p = h; while (p != NULL) {...}` (also as two `for (p = h; ...)`): the last statement that "mentions the cursor" is the second loop, so `G` stands after it, and `p = h` copies a lent pointer: false `lifetime`, then `permission`. `c4_two_walks.c` passes only because it uses `a` and `b`. The invariant stands before the `for` and names the cursor, so the cursor is declared outside and gets reused. *Fix:* "the search stops before the first statement of that block, or `for` initialization, that assigns the cursor without reading it; `G` stands before it". Add the one-variable form as a positive.

**5. Should fix. Item 5: a passed node whose OTHER link was opened gives a false `leak`.** The fold on demand runs over `v` only; the script's `fold acc(P(w_p))` needs every link's instance.
```c
while (t != NULL) { if (t->left != NULL && t->left->value == x) { hits = 1; } t = t->right; }
```
0073 item 18 opens `t->left`; nothing closes it. The message would say "a kept walk passes one node an iteration". The same for `f->items->id` in a walk over folders. *Fix:* before the step, under `v != w_p`, item 17's nested blocks over each link of `w_p`; or list it under "Not built" with a pin.

**6. Should fix. Item 12: K1's script fold can fail by an ASSERTION, and that has no row.** `fold.failed`, assertion, is "(K2)" only. A walk that stores a fresh, unwritten `malloc` block into each node's NULL payload (`n->rec = r;`, `r->x` never set) reaches it: `malloc` and a payload store are not excluded by item 1. The result is `internal` on a wrong program. *Fix:* put 0073 item 8's payload rows over `w_p` before the step (`uninitialized` or `permission`), or map the case.

**7. Should fix. Items 1 and 10: an assignment in the condition.** `while ((n = n->next) != NULL)` satisfies item 1 ("every assignment to `v` in the loop ... is `v = v->m`"), and item 10 lifts its refusal, but item 10's "Leaving by the test needs no step (`v == w_p`)" is false there: a correct program gets a false `leak`. Assignments in loop conditions are supported (`tests/scalar/while_assign_condition.c`). *Fix:* "no assignment to `v` in the condition".

**8. Should fix. Item 7: `break` out of a `switch` or a `do { } while (0)` that passes the place.** Only "a `break` or `continue` of an enclosing loop" gets a `G`. With `L` in a `case`, a later `if (x) break;`, then a use of the cursor, that path leaves with the wand: false `permission` at the next hand-over, or a false `leak` in a `void` function that falls off its end. *Fix:* "of an enclosing loop, `switch` or `do ... while (0)`".

**9. Should fix. Item 1, K2: which written unfolds and folds may stand in the loop.** "`CERASTES_UNFOLD(I(v))` is how a node is opened" does not say whether `CERASTES_UNFOLD(nodes(next))` is allowed; `b2_push_all.c` needs it before its `break`, so a strict reading refuses the port. And "no written `fold`" makes a K2 search with `return` impossible: the open node cannot be closed before the `return`. *Fix:* "K2: any written `unfold` of `I`; a written `fold` of `I(v)` over the unmoved cursor", or list the second under "Not built".

**10. Should fix. §7 "End to end" says "one give-back"; item 7 writes two for `own_walk_last.c`.** "every `return` that stands after `L` begins" includes `return last;`, which stands after the place; the spike has two (`a1_last.kw.vpr:180`, `:226`). *Fix:* "every `return` between where `L` begins and its place".

**11. Should fix. T-K against §4.** T-K: "a positive among them ...: stop". §4: "if T-K finds one, it may take at most 1.3 times its base time". Keep one.

**12. Should fix. §3, §6: nobody is told to write `unwand.py` or `cmpspike.py`.** §0's copy list has neither; §5 gives edg-backend "tools" in general. `unwand.py` gates Commits 1 to 3 (S13's `unnest.py` is the model, in `internal/pending/s13/s1/tools/`). *Fix:* name the author and a deadline in Step 0.

**13. Should fix. §3, §6: `cmpspike.py` cannot reach "equal but for the six differences".** Not in `spikes.md`'s list: (a) `a6_append`: no fold, step or `w_c` before its `break` (`kw.py` takes the first `goto` as the loop's test); (b) the wand and `PW` rows at an enclosing back edge are absent (only the K1 row is listed); (c) the invariant's wand stands after ALL user invariants, item 3 says "after the unit's invariant"; (d) K2's end row stands after `P`'s ordinary row, item 6 says before. *Fix:* list them, and settle (c) and (d). By (b), the rows that catch a wand lost by an outer loop were never run in Silicon: add that must-fail twin to Part K's list.

**14. Note. Plain C that stays refused or unproved and that §1 does not list:**
- a plain `k++` count: K1 has no length bound, so it is an overflow error (`a2_holder.c` guards it with `if (k < 1000)`), while the Context promises "a count";
- what was known about the nodes before the walk is lost (`h->value = 3;`, walk, `CERASTES_CHECK(h->value == 3)`);
- `found = p; break;` or a trailing `prev`: refused at the loop today (0070 item 11: only holders); the page should show the `return` form;
- `t = x < t->value ? t->left : t->right;`, the usual tree descent: "assigns the cursor in another way"; cheap to accept, since the proof is the same;
- a walk whose invariant holds a second structure (copying a list); any `free` in the body, even of a temporary (§1 says only "frees ... a node"; item 1 says "no `free`").

**15. Note. Item 1: a cursor advanced inside a nested loop** (`while (n) { for (k = 0; n && k < 10; k++) n = n->next; }`) makes both loops kept walks over one cursor; the inner give-back then takes the outer's instance (false error). Say "no assignment to `v` in a loop nested in it", and "`v` unmarked, its address not taken".

**16. Note. Item 14, "Nothing is assumed", is not exact.** Silver's termination plugin rewrites every `unfold` of such a method, those in `package` scripts and in `G` too, to add `inhale nestedPredicates(...)` (`NestedPredicates.scala`, `generateUnfoldNested`; `MethodCheck.scala`). I see no false fact from it: Silicon keeps only definitions from a package's path conditions. Audit K should be given it by name; R1 is its test.

**17. Note. Ownership.** `scripts/run_tests.py` is edg-backend's in §3 and test-mutator's in §5; `check.sh`'s floors go to il-analyst-L, whom §5 does not give that file; `internal/encoding.md` is owned but no part assigns S14's text.

**18. Note. §5, Fable's count.** Session 1 has the read, "goes back once, as a message to the same instance", and Audit K: three uses if the message is sent, against "twice a session at most". Say whether the message counts.

**19. Note. §2, T-K is due "before Commit 1's code" but asks what `kept_walk` names;** it needs a prototype of that function, or the text search of the Context. Say which.

## Checked
- Read: the plan; `spikes.md`, `results.txt`, `kw.py`, `make.sh`, part of `kw2.py`; the method bodies of `a1`, `a5`, `a6`, `b1`, `b2` and `n2_pairs` (long rows cut, some filtered), part of `n1`; the C programs but `b2x` and `b2y`; the record items you named, and 0038 item 7a.
- Existing `expect:` lines: a text scan of `tests/` and `doc/` for invariants `v == NULL || cerastes_owns_block(v)` over an advanced cursor found 287 loop entries. Without `free`, fold, link store or call, only the plan's three K1 files have item 1's shape, and by reading each keeps its one `leak` at its line. The three refusal pins of item 10 hold no instance, as the plan says.
- The tools that §0 copies exist, `selftest_cases101.inc` is free, `counsel.md` exists; audit snapshots are covered by `orchestrator.md` and the handoff's §4; the reader builds a loop's body before it refuses the condition, so item 10 can ask `kept_walk`.
- Silicon's source: `packageWand` and the evaluation of `perm` and `forperm`.

## Not checked
- Nothing was run: findings 1 to 8 are predictions. The VIR self-test cases, `tests/long/` loops in other spellings and the seven-file survey over users' predicates were not searched again.
- Silicon issues 757, 836 and 985 at the pin; the chunk matching behind `forperm` over a wand (`collectForPermConditions`); T-O's range conjuncts; the lint (item 13) against the lint's code; exceptions in C++.
- Two slips against your brief: one command began with `cd /tmp`, and I wrote a scan script to the scratchpad, now deleted. Nothing in the repository was touched.
