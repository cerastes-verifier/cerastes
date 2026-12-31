# il-analyst-O6: F3's last repair

## Outcome
B9 repaired, width W (null writes count). **Step 2 as briefed is not enough, so I dropped callee uses altogether** (only leaves closures out; yours to record). Both flips verify (C23, C++20). Frozen S/frozen/f3b = refs/tmp/s21-s2-f3b (6cabe26736); self-test 6275 cases, 2012 rejections, 0 problems; format --check clean. Nothing committed. No counsel call.

Refutation of step 2 (A = S/il-analyst-O6; A/p/c4_callee_parent_null_old.c): `if (v->b == NULL) { touch(v); }` with `touch` requiring `s->b == NULL || owns_block(s->b)`, then free and renew `v->b`. Every guard is a path null test; the call runs and holds nothing. Base: verified. Briefed walk (callee counted): leak@26, @30. f3b: Viper = base's.

## Against the must-lists (emitted Viper, `cmp`, C23 and C++20)
- d1, d2, d4, d7, d8, d9, h1, h2, h4, d5b: = base's (base verified: audit O6's table; not re-run).
- 86 tests of list.txt (172 files): = f3a's. Four pins: = f3a's.
- O4, O5, O5ref, O3w, O4r, q2308: = f3a's except x6, a4, r16 (= base's) and a3. x6 (wrong): still refused (run: invalid-free@25). a3: still exit 1. r16 goes back to base's, which O5 reports verified: one fewer right program refused.
- W against N: only x6 and d8 differed; N took d8 in (`v->b = NULL; refill(v)`). The flips were unchanged in both.

## My programs (A/p, A/runs/results.txt; C23)
| program | base | new |
|---|---|---|
| b1, b5: null, then callee (1) | verified | = base |
| a2: callee guard off (2) | verified | = base |
| a3: clause guard off (2) | verified | verified |
| b4: function pointer writes the parent (3) | verified | = base |
| c3: clause behind `v->b == NULL \|\|` | verified | verified |
| t1 `a = t;`, l1 loop in loop | verified | = base |
| **g1** `goto` out, load in a branch never taken | verified | **leak** (2308) |
| **g4** `switch` case never taken, load | verified | **leak** (2308) |
| d3, u2 (user's block site), g5 (`goto` forward), m2 (two closures), r4 | refused | verified |
| r1, r2, r3, r5, s1, s2, l2, u1 (load or call behind a member test) | refused | refused |
Backward `goto`: rejected by the front end. m1's base run timed out (300 s; superseded by m2). No other shape found that base verifies and f3b refuses.

## Stays refused though base verifies
g1, g4; and from O5's report, Viper = f3a's, not re-run: h1e, a2, O4r r1, r3; the two 2308 pins. All use the member only in code that never runs.

## Kinds (step 3): write to the member / to a pointer above / use
| kind | sees |
|---|---|
| Store (struct copies too), StoreE | yes / yes / operands |
| Assign, Decl, AssignE | n.a. / root local / operands |
| ArrayCopy, ArrayZero | yes (new for the member) / yes / address |
| Call: direct, function-pointer dispatcher, GhostCall, library (calloc, realloc) | `callee_may_store`, wide for both / no use |
| Call whose contract holds a predicate instance | counts as Stored |
| Fold, Unfold, GiveBack, Label, any unlisted kind | counts as Stored |
A contract that takes a cell and gives nothing back (`free`) is no write, as before. memcpy/memset write `char` cells, so reach no pointer cell (not probed).

## Rule text as the code is (record item 2)
*Used:* "An invariant, the measure or a ghost condition loads the member behind no guard but null tests of the closure's own path (`p != NULL &&`, `p == NULL ||`, a `?:` on one; a quantifier's body is not looked at); or the loop's first access to the member, in program order, is a load by the closure's own path whose value does more than stand in a comparison or a condition. A call is no use: its contract may hold the block behind a test that is false where the call runs."
*Stored first:* "Where before that load, in program order, the loop may write a pointer of the path above the member (by name, through a pointer, by an array copy or fill, by a callee; the null constant too), or may store the member (the same ways, a callee whatever path it goes by), or meets a label, `fold`, `unfold`, give-back or a call whose contract holds a predicate instance, the closure stays out. So it does where the path has a shape the walk does not know." (The loop-inside and array-member sentences stand.)
*Limit (2308):* drop "or calls with the structure a function whose contract holds the member's block": "a right loop that verified before is refused only where it loads the member, by its own path, in code that never runs" (not refuted by me).
memory.adoc and m8.md need the same.

## Self-test (selftest_cases123.inc; selftest.cpp also needed `define_loop_owners()`)
- F4's five cases removed.
- New: lown_out_stored_parent[_leak], lown_out_guarded_call[_leak], lown_out_guarded_clause[_leak].
- **Changed programs** in the lown_live_* and lown_entry_root_type_named cases with a dead write: it, and ReplaceLeak's store, now stand behind the use (before it the closure goes out and six ghost checks failed). What they check is unchanged.
- The 16 new or changed files match their headers in Silicon.

## Not run
Silicon on the 86 tests (Viper = f3a's) other than the flips; the harness; the whole-tree proof; lint; mutants; C++20 runs of my programs. The emitted form is unchanged for the lint: only which closures get `hdb_`/`nul_`. Worktrees S/f3a-wt, S/f3b-wt remain.
