# il-analyst-b report 1 (M4.7 s4): 722 (b), the half in src/vir and src/viper; sizes of D5 and of 740's three forms

**Outcome: built in the side worktree `s4/side722`, nothing of it in `$W`.** [R] Self-test 4971 lowering / 1515 rejection cases, 0 problems; every file of `il-analyst/st-c13` byte-identical (0 differ, 0 missing, 54 new files, all `fnptr_pred_*`);
27 new lowering cases pass Silicon (`il-analyst-b/sil-6.log`: 27 passed, 0 failed); `format.sh --check` 145 files conform. **The encoder half and the lint half are not built; no C program has run end to end.**
Carry-over: `il-analyst-b/src722.diff` (6 files, +643 -8); `git -C $W apply --check` passes against `$W` as of 02:56Z (check.cpp, lower.cpp, vir.h, selftest.cpp, selftest_cases80.inc unchanged there since the snapshot). `selftest_cases81.inc` is new:
`git add -N` it in `$W` after applying.

## Decisions for you
1. **`plain()` does not count member clauses** (my recommendation, built): a predicate with only `p->cb != NULL` is, for the direct form `cerastes_unfolding` and for a getter's pointer uses, "as for a structure without the member" (D1). The other
   choice (count them) refuses the direct form over such a predicate and prints "unfolds a predicate that nests an instance", which is wrong text. No soundness difference that I can see: neither a getter nor the direct form can read `p->cb` [R: `check.cpp` refuses a K value in a specification function; case `fnptr_pred_rej_getter_reads_the_callback`].
2. **D4 needs no encoder work** [R: record 0069 item 4 and 0070 item 4, an instance stands only in the contract of a function with a body]. A function without a body sees the member through its parameter type `struct s *`: that is Part C's type walk.
3. The written forms: `!= NULL`, `!= 0`, `NULL != p->cb` are the same node; the **bare `p->cb` is not** (C: the field read itself is the `&&` operand; C++: a compiler-generated `eok_bool_cast`), so D2's "if and only if" refuses it in both modes. [R: `il-analyst-b/probe/p1.il`, `p2.il`, `tree.py`]

## What is built (`src722.diff`)
- `vir.h`: `PredicateBody::MemberClause {member, member_name, loc, null_text}` in `member_clauses`, data only (no `Expr`), so no walker of `clauses` changes.
- `check.cpp`: `member_clause_rules` (a user's predicate over a structure; the member is K and is the name given; one per member); `FnRules::predicate_rule` now refuses only a predicate over a CELL (`K *p`). The flipped case:
  `fnptr_rej_predicate` (cases80) -> `fnptr_rej_predicate_over_a_cell`.
- `lower.cpp`: the conjunct in the Viper predicate (after the getter clauses, inside `(p != null) ==>`), one `fold` row per clause (category `fold`, "folds `box(p)` while `p->cb != NULL` may not hold", note "this is a value clause of `box`"),
  under the guard, after the nested instance's and the getter-clause rows. `unfold` needs nothing. `pg_..__wf` assumes nothing for it (no ghost of a K cell exists).
- Walkers looked at: `vir.cpp` predicate-graph and nested-link readers (links only), `inserted_unfold`/`fold_on_demand` (list predicates only, so no user predicate is ever folded implicitly), the three `plain()` sites of `encode.cpp`.
- Cases (`selftest_cases81.inc`): plain, guarded (`fold box(NULL)`), two callbacks, a recursive list with BOTH clause kinds and a recursive function with a getter measure; each with: without the clause (`null-dereference` at the call),
  null stored between `unfold` and `fold`, `calloc` then `fold`, unwritten then `fold` (`uninitialized` and `fold`), `check false` after the `unfold` and at the ends of bodies (separate programs: nothing after a failed `check false` is reported,
  and Silicon reports only the first of two false rows in a row), a getter over another member and its false twin, 5 check.cpp refusals.

## For the others
- edg-backend and lint-owner: **`$S/interface-notes-722.md`** (the reader's exact shape; the emitted text). `lint_viper.py` of `$W` today gives 57 problems on my samples (`il-analyst-b/lint.log`), all the four grammar gaps listed there.
- [R] In `$W`'s Part C build (copy of `build/cerastes`), a predicate over a K structure is already a user diagnostic from `check.cpp` ("is over a structure with a pointer to a function (M4.7, not built yet)", tag `unsupported_expression`,
  `il-analyst-b/probe/pred.log`); this diff removes that row, and the encoder's reader needs no change to let the member through (`judge_signature`: VIR's K is `is_int`, not a pointer member). Until the reader takes the clause, `p->cb != NULL` falls into today's `predicate` refusals.

## D5: list nodes and `owning` payloads that hold one: **small, under two hours; I would build it** (nothing built)
- [R] probe (not kept; `il-analyst-b/sil-probe.log`: 2 passed): a node predicate over `struct node { cb; struct node *next [[owning]]; }` lowers as it is; `unfold`, `if (a->cb != NULL)` call, `fold` verifies; the untested call is `null-dereference`.
  **VIR: no change** (2 or 3 self-test cases).
- **One catch [R]:** `check.cpp` requires every node predicate before every routine ("a list predicate is added after a routine that is not one", record 0071 item 2), and K's two synthesized functions are routines: my probe hit it until they
  were created after the node predicate. [I] The reader makes node predicates when the outermost `struct_info` returns and K's functions lazily, but a contract type's contract is encoded while types are read (`encode.cpp` `encode_contract(nullptr, k->ext, ..)`):
  one C probe of a list whose node holds a CONTRACT type's callback will tell; if it trips, the rule needs to skip `fn_ext`/`fn_dispatch` functions.
- Encoder: remove the two refusals (the node's member; an owned payload structure, both "predicate over a function pointer"); I did not probe the payload structure. Lint: the fn leaf kind (the same change 722 (b) needs). Tests: a handler list
  (push, run all with the test, dispose), the untested call, `calloc` node.
- A limit to state: cerastes writes the node predicate, so **no fact about a node's callback can be stated**: every call through a list node tests it first (natural C). Non-null without a test needs the user's own predicate (722 (b)).
- Estimate (my time as an agent; this half of 722 (b) took 25 minutes): reader 30 min, tests 20, lint 20, cases 15: about 1.5 h plus its audit. Audit looks at: no range and no fact on a node's cell, zero fill (`calloc` node), the inserted `fold`/`unfold`
  paths, item 7/8's type walk through an `owning` member in a bodiless function's parameter, and the order rule.

## 740, the three forms (sizes, nothing built; agent hours, audit extra)
| form | what each part needs | hours | what an audit looks at |
|---|---|---|---|
| `p->cb == NULL` (an "off" state) | VIR: an `op` on the clause, condition and message, cases; reader: `eok_eq`; lint: the conjunct and row with `== 0`; tests | ~1 | the row per clause is owed (assumed at `unfold` only what `fold` checked). Use is narrow: no `\|\|`, so "set or null" is two predicates |
| `== f`, `!= f` | a designator in a predicate body is a **conversion site**: `f` becomes an implementer and escaped, K identity, a dispatcher made from a specification body; `check.cpp` opens "a K value in a specification function" in exactly this place; lint; tests | ~3 | item 4's refusals there (casts, `main`, `pure`, `noreturn`, signature), item 8's escaped set and `static` atoms, reading order against the dispatcher. **Little gain:** knowing `cb == f` gives no contract stronger than K's |
| a getter returning the callback | first **Part R** (a K result); a `pure` function with a K result (Viper function, `__wf`, no range), getter `ensures` with `!= NULL`, lint `pg_` rules over `fn_` cells, reader, tests | ~3 to 4, after Part R | value identity across calls (K), definedness of the `pg_` function under a guard. Getters are contract-only (record 0062 item 4: a `pure` function is not called in code), so it serves contracts that say WHICH callback is held, not calls |

## Not done
No encoder or lint change; no C test; no `run_tests.py` over `tests/` (my cases change no existing program's Viper: the new code is gated on a non-empty `member_clauses` [I], and the self-test bytes are unchanged [R]); C++ not run (nothing language-specific in VIR).
I used at most 2 Silicon runs at a time; no process of mine is left. `git add -N src/viper/selftest_cases81.inc` was run in the side worktree only.
