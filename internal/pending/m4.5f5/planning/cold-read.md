# M4.5f5 planning: the cold read of the plan's draft (2026-12-08)

Verbatim report of a fresh agent (Plan type, no advisor) that read the plan's first draft, the three programs, the
handoff, the record items the draft amends and the code, and attacked it. It found no wrong program that verifies
under the draft's §2, one blocking item and nine should-fix items. "plan:N" in the report is a line of that draft, not
of the plan as filed. What the plan (`.claude/plans/m4-5f5-owning-trees-and-mutual-cycles.md`) did with each item:

- **B1 taken:** F1 names the third pinned false alarm (`own_list_call_stack_and_node_both_empty.c`) and the lint
  fixture `list_pair.vpr` with its map and lint cases; F3 says "unchanged by Commit 3".
- **S1 taken:** the sibling row per pair of payloads of one pointee type (item 8), its twin in S59 (p) and Part P.
- **S2 taken:** item 10 says which instance is implied (written over a bare parameter; a closure's never) and that
  the reader puts it into `decreases_`.
- **S3 taken:** S59 runs in two groups; (r), (t) and their (c) rows gate the record and Part A.
- **S4 put to the owner (question 569):** one row, four sessions, likely five, with §5's overflow rule.
- **S5 taken:** (m) and (n) are two rows with their own "Otherwise".
- **S6 taken:** item 3 names the VIR definition, its owner and `check.cpp`'s agreement rule; Part C starts with it.
- **S7 taken** (`memory.adoc:2627-2629`). **S8 taken:** the descending loop moved to Part B, a loop row in S59 (r).
- **S9 taken:** the lint over a regeneration runs alone.
- **C1 put to the owner (question 568):** "Build it". **C2 kept:** the written function measure (question 557's
  answer applied to functions; the Annotations page's example). **C3 taken:** (E) gains `shelf`. **C4:** the integer
  payload kept (the owner's form of question 560 as one object), a cycle of three kept as one test of the node rule,
  the holder of a tree per iteration kept (Q-2's dialog named it).
- **N1 to N8 taken** (texts by links; `m` a link; pairs of one predicate or two; F5 listed at Step 0; a holder held
  otherwise than by a `requires` site stays `lifetime`; the guarded read; `--strict-owner`; the payload's refusal
  lifted last). N9 confirmed the pins, messages and free names. The `main` of (E) is written out in `port.md`.

After the cold read the advisor's last review added: F3 covers the regenerated maps by rule (`vprdiff` compares
maps); item 11 says where the reader's local is declared, with a test of each call form inside a loop; `port.md`
holds whole programs; an advisor checkpoint before Commit 3; the hour-10 rule for every session.

---

**Headline: one blocking item — item 6 flips a third pinned test and changes a committed lint fixture that F1 does not list, so the plan's own stop rule fires in session 1. I found no wrong program that verifies under §2 as written. Nine should-fix items follow.**

`R` = `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f4`. "plan:N" is a line of the draft. Nothing was built or run; the advisor was not called, per your rule.

## Blocking

**B1. F1 is incomplete for item 6.**
- `R/tests/memory/negative/own_list_call_stack_and_node_both_empty.c:1,4` (READ) expects `error permission @ L35` and says "two null instances … PINNED FALSE ALARM". Its `both(s, n)` hands over the lists of `s->head` and `n->next`, both null. Under item 6 the guarded row passes and the second instance folds its own `P(null)`, so it verifies (INFER, walked). F1 (plan:108-114) lists only `own_list_pair_two_empty.c` and `own_list_limit_loop_two_empty.c`.
- `R/scripts/testdata/predicates/list_pair.vpr` and its `.map` hold four list pair rows (READ: map lines 184, 255, 320, 383). `list_pair.c`'s header says they are the emitter's output "copied unedited", and item 6 changes what the emitter writes there (INFER). `R/scripts/test_lint_viper.py:24817, 24887, 24931-25084` (READ) anchors cases U16, L14-L17 and SP4 on that fixture. F1 does not name it, and F3 (plan:116-119) says its `.vpr` is unchanged.
- Plan:104-107 and §9 make each of these a stop. `R/internal/handoff.md:82-85` (READ) pre-approves only listed pins.
- **Fix:** add the third pin to F1. Name `list_pair.vpr`, its map and those lint cases as Commit 1's regenerated fixture, and reword F3 to "unchanged in Commit 3".

## No soundness blocker: what I tried

- **Item 6.** A non-null instance cannot be held twice, because its unit carries the liveness cell at `write` (`R/src/vir/lower.cpp:9710-9719`, READ). `P(null)`'s body is under `p != null ==>` (:9773-9776, READ), so the extra fold gives nothing. `a == b != null` fails the row in either order and among three instances (:10083-10096, READ). For P and Q over different types, each first instance folds its own null unit through the `perm < write` guard (:10001-10053, READ). `instance_rows` has loop entry and back-edge modes (:10056-10062, READ).
- **Item 8.** `t->left = t->right = x` passes both stores and fails the sibling row. `t->left = t` and a child that is an ancestor fail the held row, because the node is open. Viper's fold is behind each (INFER).
- **Item 2.** Two nodes sharing a payload, and a dangling payload, both fail the token row of the second fold. A payload into the node's own block fails the cell rows. The same-node case is S1 (INFER).
- **Item 10** (plugin READ):
  - Every call into the caller's cycle gets the check when the caller has a tuple (`MethodCheck.scala:66-106`). `R/src/viper/emit.cpp:442-459` always writes a clause, so the "no tuple, no check" branch (:108-110) is unreachable.
  - A callee with the bare `decreases` fails, and an integer/instance mix fails (`DecreasesCheck.scala:129-146`). So a cycle with an unmeasured or integer-measured member fails closed even if cerastes's own refusal is missed.
  - Instances of different predicates compare, since there is one `PredicateInstance` type (`predicate_instance.vpr`).
  - The caller's tuple is under `Old` (:83-84) over the formal `p_…`, while bodies use the copy `v_…` (`list_pair.vpr:40, 62`, READ). So the measure reads the entry value.
  - Nesting facts come only from an `unfold`, and an unfold of `P(null)` inhales none (`NestedPredicates.scala:34-37, 108-121`). An implied measure on an instance that does not shrink fails `termination`.
- **Item 11.** Arguments are constants or unmarked variables whose address is not taken (`R/src/backend/encode.cpp:10288-10325`, READ), and `v` is such a variable, so the callee cannot change it. `v->m = f(v)` folds `v` away at the call, and the store then fails `permission` (INFER).
- **Item 13.** The token and cells stay inside the framed instance, so the loop cannot free the head. A loop that stores NULL into `s->head` is caught by the function's leak row (`lower.cpp:21911-21966`, READ). The invariant is exhaled before it is inhaled, so nothing is assumed.
- **Item 14.** The loop is a predicate loop, so both back-edge leak rows apply (`lower.cpp:27402-27418`, READ). The four D7 pins all hand over a variable the body declares (READ).
- **Item 5.** With `return t`, one unit moves. An `ensures` over both `t` and `r` with `r == t != null` fails the pair row.

## Should fix

**S1. Item 8 has no row for two payloads of one node that share a block.** With `n->a = x; n->b = x;`, both payloads' rows pass because asserts consume nothing. Only Viper's fold fails, as `internal`, against record 0070 item 6 "never the only check" (`R/internal/decisions/0070-recursive-predicates.md:85-86`, READ). **Fix:** add a row per pair of payloads of one pointee type, or refuse a node with two payloads (no consumer has two). Add the twin to S59 (p).

**S2. Item 10's implied rule is ambiguous** (plan:187-188). It does not say whether the instance a block site's closure holds over a loaded leaf (`requires(cerastes_owns_block(f))`) counts as "exactly one node instance". "(then `missing_decreases` does not fire)" can also be read as skipping the rule. **Fix:** say "a written instance over a bare parameter; a closure's instance never". State that the reader puts the implied measure into `decreases_`, so that `lower.cpp:17927-17951` and the emitter read one datum.

**S3. Session 1's clock does not close.** S59 is 240 minutes over six fixture families and starts only "once the Silicon jar is built" (plan:229, 250), yet the spikes end at hour 4 and the record is filed at 4.5 (plan:245). M4.5f4's session 1 had a 180-minute spike and two compactions (`R/internal/status.md:207-209`, READ). **Fix:** gate the record and Part A on (r), (t) and their (c) rows. Run (m), (p) and (l) beside Part A, each gating its own part.

**S4. Session 3 is overloaded.** Parts C and P are each a new predicate shape with a full audit and a lint audit. M4.5f4 planned 50, 40 and 45 test files and landed about 95, 74 and 110 (`R/.claude/plans/m4-5f4-recursive-owning-fields.md:296, 323, 335`; `status.md:184, 108`, READ). The draft's 190 files will likely be near 400. **Fix:** plan five sessions, or state now that Part P moves to session 4 if Commit 4 lands after hour 6.

**S5. S59 (m)'s "Otherwise" bundles two things** (plan:237). A link into another cycle needs no mutual predicate. The row does not say whether it survives a mutual failure, or what happens to F4, consumer (F), Part D's file and the session count. **Fix:** make them two rows with their own "Otherwise".

**S6. Item 3 is assigned to nobody after A1.** A2 has items 2, 6, 7, 8, 12 and A3 has 1, 4, 5, 9 (plan:260-263). Part C names no owner for the VIR definition. Item 1 puts the node test in the front end's field lists and item 3 says "one definition, in the VIR": that is two tests. `R/src/vir/check.cpp:2127` (READ) keys the "site without its instance" backstop on `self_owning_member`, which is false for a mutual node. **Fix:** name the VIR function and the il-analyst as its owner. Add a checker rule that the reader's `PL_` predicates and the VIR's node set agree.

**S7. The page list misses `R/doc/modules/ROOT/pages/memory.adoc:2627-2629`** (READ): "a call inside a loop that hands over a structure … (a `struct stack *` passed to `stack_dispose` in a loop)". Item 14 lifts exactly that. **Fix:** add it to Commit 3's sentences.

**S8. Part A names a test that cannot be a positive before Part B.** "A loop that descends one side of a tree and frees as it goes" (plan:268) leaks the other subtree without a recursive disposer. It also rests on item 10's loop sentence, which Part A's item list omits. A tree instance as a loop's measure has no S59 row. **Fix:** move it to Part B or make it a `leak` twin. Add item 10 (loops) to Part A and a tree loop to S59 (t).

**S9. The lint-owner's share is 1 run** (plan:48-50), but `R/internal/handoff.md:80-81` (READ) says the lint over a regeneration starts about 18 `java` processes and counts as a lane. **Fix:** say the commit proofs' lint runs alone with a `--jobs` cap.

## The consumers, walked

Each verifies once its part lands (INFER from the rows; today's refusals READ). Today these refuse: the tree (`encode.cpp:35799`), the result instance (:8435), the function measure (:26411), `f(t->left)` and `t->left = f()` (:10367-10385), the mutual cycle (:35819).

- **`tree_insert`** (Part B): the `if` condition gets the inserted unfold; item 11 makes the two locals; the store's second disjunct holds. At `return t` only `t` is open, and the sibling row follows from the two liveness cells. The fresh leaf needs item 8's two null folds, not item 6.
- **`tree_contains`** (Part B): a call as a local's initializer is admitted (`check.cpp:2064-2065`, READ). The unit goes out and comes back, then the fold on demand runs.
- **`tree_dispose`** (Part B): two calls on unchanged subtrees, then `free(t)` on the open node.
- **`main` of (T)**: `tree_insert(NULL, 5)` folds `P(null)` at the call.
- **`folder_new`, `folder_wrap`** (Part C): the written fold of `i` has no sibling row because its links are of two predicates. `return f` then finds the list of `i` held.
- **`folder_add`** (Part C): a site over a one-link node; a list node's site is admitted this way today (0071 item 5; `encode.cpp:7666-7697`, READ).
- **`folder_dispose`, `items_dispose`**: implied measures of two predicates compare.
- **`main` of (F)**: `folder_add(b, 10)` gets the inserted unfold of `b` (0071 item 6's atom trigger). `folder_dispose(b)` folds back on demand.
- **`entry_push`, `entry_pop`** (Part P): the payload store is 0055's; the payload's rows run at the fold.
- **`entries_dispose`** (Part P): the predicate loop admits `rec`, declared in the body (`encode.cpp:27520-27533`, `check.cpp:8092-8103`, READ). `free(rec)` uses the unfolded clause. An unfreed record meets the back edge's token row (`lower.cpp:27402-27412`, READ).
- **`main` of (E)** is not described in the programs.

No first failing row found. The one unproven step is the method form of the measure, which S59 (r) covers.

## Consumer rule

**C1. Item 6 has no consumer among the three programs.** No contract or invariant of (T), (F) or (E) holds two instances of one predicate. A leaf's fold needs item 8's per-link null folds, not the pair row (`fold_on_demand` emits none, `lower.cpp:9995-10054`, READ). §1's "every leaf of (T); `folder_wrap`" is true only of the sibling row. The same holds for a block site over a node with two links. Item 6 is also the only item that changes M4.5f4's Viper, pins and lint fixture (B1). **Fix:** put it to the owner as lifting a listed false alarm, or keep the strict row and refuse a site over two links of one predicate (M8).

**C2. The written function measure** has no user: every consumer's measure is implied. **Fix:** name one, or refuse it (M8).

**C3. A link into another cycle** ("nested lists") is in no program. **Fix:** give (E) or (F) such a member, so that Part D tests it.

**C4. Minor:** an integer payload (question 560's form was the `char *` deferred to M4.6), "a cycle of three", and a holder of a tree per iteration (Q-2 named stacks and nodes). **Fix:** name each one's consumer or pin it.

## Notes

- **N1.** Item 1 calls a list node "the node with one owning member". By that wording (E)'s entry is not one, and item 2 gives it "the nodes `e` owns". **Fix:** key the texts on links.
- **N2.** Item 11's `v->m = f(...)` does not say whether `m` must be a link.
- **N3.** Item 6 also changes the row between instances of two different node predicates. F1 says "of one list predicate". No existing positive has two list types (only two negatives, by grep).
- **N4.** F5's "every pin of an owning pointer … beside a link" is a rule, not a list. **Fix:** list the files at Step 0 and add them to the record.
- **N5.** D6 covers a `requires` site only. A holder held by a local (`s = create_stack();` then a loop loading `s->head`) stays `lifetime` and is not in §1's limits.
- **N6.** Item 13 writes `eb := L` unguarded. **Fix:** guard the read as item 12's snapshot is guarded.
- **N7.** `--strict-owner` on the three programs is unstated (0071's M8 entry refuses a new node in a plain local).
- **N8.** Part P has no "refusal lifted last" sentence, as Parts A and C have.
- **N9.** Verified as the draft states: the seven M4.5f5-named pins match F1 to F5; the code messages match plan:124; six maps hold the call row; record 0073, S12 and M4.5f6 are free.

### Critical Files for Implementation
- /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f4/src/vir/lower.cpp
- /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f4/src/backend/encode.cpp
- /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f4/src/vir/check.cpp
- /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f4/scripts/testdata/predicates/list_pair.vpr
- /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f4/tests/memory/negative/own_list_call_stack_and_node_both_empty.c
