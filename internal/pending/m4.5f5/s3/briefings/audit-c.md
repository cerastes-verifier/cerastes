# Audit C (M4.5f5 session 3): mutual cycles, links into another cycle, a link read through a holder — one full round, 90 minutes

You are the soundness-auditor (read-only; never edit, write or commit; never call the `advisor` tool). Hand your
report back as text; the orchestrator saves it as `build/m4.5f5/s3/auditor-report-<n>.md`.

**Context.** cerastes is a C/C++ verifier (EDG front end -> VIR -> Viper/Silicon -> Z3). A wrong program reported as
"verified" is the worst outcome. Record 0073 (`internal/decisions/0073-owning-trees-and-mutual-cycles.md` in AUDIT_WT;
read items 1 to 4, 6, 8, 10, 11 and 12, and the facts rows S59 (m), (n), (c)) generalizes a list node to a **node**:
any structure on a cycle of `owning` members. Commits 1 to 3 built nodes whose links all point to their own type
(lists, trees). Part C (this snapshot) builds the rest: structures that own each other (`struct folder {
CERASTES_OWNING struct item *items; }; struct item { CERASTES_OWNING struct item *next; CERASTES_OWNING struct folder
*sub; };`), a node with a link into another cycle (`struct shelf { CERASTES_OWNING struct shelf *next; CERASTES_OWNING
struct entry *entries; };`), recursion through two predicates (`folder_dispose`/`items_dispose` with instance
measures of different predicates), and the owner's item 2: a link read through a holder, `tree_dispose(s->root);` and
`s->root = tree_insert(s->root, v);` (item 11, "Through a holder"). The hand-written Viper the design was checked on:
`tests/viper-smoke/memory/s59_m_*.vpr`, `s59_n_*.vpr`.

**Scope.** `git -C AUDIT_WT diff BASE SNAP -- src tests` (named in your prompt). The agents' reports (read, do not
trust): `build/m4.5f5/s3/il-analyst-report-*.md`, `edg-backend-report-*.md`, `test-mutator-report-*.md` and the API
note `build/m4.5f5/s3/partc-api.md`, in the main worktree.

**Questions:**
1. **Termination of the tool:** can any traversal loop on a cycle of owning members of any length (the reader's node
   test over the front end's field lists, `vir::is_node`/`holds_node`/`node_links`, the closure of a block site, the
   predicate bodies, `check.cpp`'s rules, the lowering's folds, the leak rows)? Probe cycles of 2, 3 and 5 structures,
   forward declarations in both orders, a cycle with a by-value member in it (must stay refused, M8).
2. **The unit of another predicate is guarded exactly as its own:** the body's nested unit and its liveness `acc`
   under `!= null` per link; the fold's empty instance `fold acc(Q(null), write)` with Q the LINK's pointee predicate;
   the held row `perm(Q(a.m)) >= write`; the store row; the value rule; the sibling row only between links of one
   predicate (is a missing sibling row between links of DIFFERENT predicates sound? two pointers of different types
   can only alias through a cast, which is refused: check); the pair row between instances of two predicates.
3. **A user's predicate still cannot join a cycle**, nor nest a node predicate, nor be nested in one; a cycle of user
   predicates stays refused.
4. **Measures through two predicates:** can a call in a recursion cycle meet the termination check without descending
   (a call on the same instance, on a fresh node, on a node of the other predicate that is not nested in the caller's
   instance, after a fold back)? Does every cycle take instance measures of node predicates only, or is it refused?
5. **Item 2 (holder):** the reader-made local cannot be named by the program; the evaluation order C fixes is kept
   (`s->root = f(s->root, ...)`); a holder whose leaf is null; the holder inside a loop it holds or declares; the
   site's closure after the call (the holder's leaf after `tree_dispose(s->root)` without a store: a use is an error;
   after the store: the new tree held); a holder that is not a block site; `a->s->root` and a macro call stay refused.
6. **Texts:** each new row names the right structure and noun ("the nodes `f` owns", "may not get fewer").
7. **Vacuity:** `CERASTES_CHECK(0)` after each contract and invariant of the new positives is reported (each link null
   and not).
8. **No other program changes:** the edg-backend's proofs (`vprdiff` against the baseline, `rejections.py --base`);
   spot-check a list and a tree program's Viper byte for byte.

**Running things:** the frozen binaries in AUDIT_WT/build (`. AUDIT_WT/build/env.sh`; `$CERASTES_VERIFY verify <file>
--keep-vpr <path>`); probes in your own scratch directory; at most 4 verifier runs at once, none while a
`run_tests.py`, `viper_mutate.py` or a whole-regeneration `lint_viper.py` runs (`ps -eo args | awk '$1 ~ /python/ &&
/run_tests.py|viper_mutate.py|lint_viper.py/'` empty; check `pgrep -c java` before a batch). Output: verdict first, then
numbered issues with file:line and severity (blocking: a wrong program can verify / should fix / note), and what you
reproduced and did not run. Stop every process you start.
