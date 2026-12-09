# Part C: Commit 4, mutual cycles and links into another cycle (record 0073 items 1 to 3 whole; every item for a link whose pointee is another node), with the owner's item 2 — shared briefing

Read with `build/m4.5f5/s3/briefings/common.md`; record 0073 (all of it: items 1 to 4, 8, 10 and 11 as amended in
session 3, 12, 16; the facts rows S59 (m), (n), (c)); the plan's §5 "Part C" and §1's F4. Behind them:
`internal/pending/m4.5f5/planning/cycles.md` sections 1 (cycle detection and the list-node test), 2 (predicate graph
and body shapes), 4 (what may hold a list), 6, "Sites to change" and the Traps (lines have moved since the planning:
find each site by name); `internal/pending/m4.5f5/planning/port.md` (F) (the folder program) and (E)'s `shelf` (a link
into another cycle); spike S59 (m) and (n): `tests/viper-smoke/memory/s59_m_*.vpr`, `s59_n_*.vpr` (the exact Viper,
hand-written in the emitted style and run by Silicon; report `build/m4.5f5/s1/il-analyst-s59b-report-1.md`). Session
2's API note `internal/pending/m4.5f5/s2/partb-api.md` shows the API-note-first pattern that worked.

**Why.** Until now a node is a structure whose links all point to its own type (a list, a tree): `is_node_link(st, m)`
(`src/vir/vir.cpp`, `vir.h:1365`) is "points to `st` itself". Part C makes a node any structure on a cycle of the
owning graph (record 0073 item 1), so that structures that own each other verify (`struct folder { CERASTES_OWNING
struct item *items; }; struct item { CERASTES_OWNING struct item *next; CERASTES_OWNING struct folder *sub; };`), and
so does a node with a link into another cycle (`struct shelf { CERASTES_OWNING struct shelf *next; CERASTES_OWNING
struct entry *entries; };` over a plain `entry` list). Today both are refused ("a cycle through another structure is
Part C of M4.5f5", `src/backend/encode.cpp`, three sites near 36043, 36114, 36141).

**Settled (do not re-decide):**
- **Order (record 0073 item 3, a soundness order):** FIRST item 3's one definition (`is_node`, `holds_node`,
  `is_node_link`) over any cycle of the owning graph, with `check.cpp`'s agreement rule (every node of the VIR has its
  node predicate, no other structure has one), in place and proven while the reader still refuses every new shape (a
  mutual cycle passes today's guards and a closure would recurse without end). The reader's refusal of a mutual cycle
  and of a link into another cycle is lifted LAST, after every rule below is in.
- **Links to another node** (items 2, 4, 7, 8, 12): everywhere a rule used "the node's own predicate" for a link it now
  uses **the link's pointee predicate** `Q`: the body's nested unit, the closure's instance per link leaf, the store row
  (`perm(Q(x)) >= write`), the fold's empty instance (`fold acc(Q(null), write)`), held row and liveness row, the value
  rule, the leak rows' texts. The sibling row stands only between two links of ONE pointee predicate (item 8). Texts by
  item 2: "the nodes `a` owns" for a node whose links do not all point to its own type.
- **Predicates** (item 2): one per node, each added before any routine is encoded and after every structure its links
  reach is read; the predicates of a cycle are created together (they nest each other). `check.cpp` and the lint admit
  a cycle of predicates only among node predicates; no user's predicate nests one; a user's predicate cycle stays
  refused (`predbody_cycle_*` self-test cases must not change).
- **Measures** (item 10, as amended): a recursion cycle may take instance measures of different node predicates
  (`folder_dispose` with `PL(folder)` and `items_dispose` with `PL(item)` call each other; S59 (m) verifies it with
  the implied measures). `check.cpp`'s instance-measure rule must admit it (every function of the cycle takes one
  instance measure of a node predicate; the predicates may differ). The termination text by item 2's noun: "... the
  nodes `t` owns may not get fewer" (list: shorter; tree: smaller).
- **The owner's item 2 (record 0073 item 11, "Through a holder"):** an argument `s->m` (`s` a parameter, or a local
  whose address is not taken, unmarked, pointing to a structure that is not a node; `m` an owning member whose pointee
  is a node) is read through a local the reader makes, as item 11 does for a node's link, in every position item 11's
  first sentence names; no `unfold` first. `tree_dispose(s->root);` with `struct set { CERASTES_OWNING struct tree
  *root; }` verifies. **The store `s->m = f(...)` through a holder is built too** (the owner, 13:26 UTC: "Build both"; record 0073
  item 11 as amended): the call assigned to a local the reader makes, then the store `s->m = <the local>`.
  A holder reached through another member, a holder that is a node's member, and a call from a macro
  expansion stay refused (M8).
- **F4 (pre-approved):** `tests/memory/negative/reject_owning_field_mutual.c` retired (deleted in the working tree,
  replaced by tests whose forms now verify, and twins); the VIR self-test case `owning_field_cycle_pair`
  (`selftest_cases23.inc`) made positive (by the owner's rule for the row: a positive case plus a twin that stays
  refused); `negative/own_list_reject_cycle_by_value.c` keeps its `expect:` line, its message names M8 (a cycle
  through a by-value member, record 0073 "Not built"). Every message in `src/` that names Part C or M4.5f5 for a form
  Part C builds is lifted with its form; one that stays refused names its new home. Any other change to an existing
  test's verdict, an existing program's Viper or map, a self-test case or a lint case: STOP and report.
- **Carried from session 2 (handoff §3):** an outer loop's place with a copy of the head compared in an inner loop
  verifies, soundly (`internal/pending/m4.5f5/s2/probes/m7_inner_uses_copy.c`): filed as a positive with Part C's tests,
  with a twin (the inner loop frees through the copy: refused at the loop).

**By agent:**
- **il-analyst** (`src/vir`, `src/viper`; the one holder of `lower.cpp`): FIRST an API note
  `build/m4.5f5/s3/partc-api.md` (no code): the definition of item 3 over any cycle and where it lives; how
  `PredicateBody`'s links carry each link's pointee predicate (callee, member, text) and what edg-backend must hand
  you; every lowering/check site that today assumes a link's pointee is the node's own predicate (search
  `self_owning_member`, `link_cell`, `link_leaf`, `node_links`, the fold, `instance_rows`, `leaf_value_rule`, the leak
  rows, the termination text); `check.cpp`'s cycle, list, agreement and instance-measure rules as they will read.
  Then, after the orchestrator accepts the note AND says item 1's snapshot is cut: item 3's definition + agreement
  rule (behaviour-neutral: the reader still refuses every new shape; prove it); then the links-to-another-node rules
  and `check.cpp`; self-test cases for each (positive and twin; `owning_field_cycle_pair` by the owner's rule). Your
  share: 3 verifier runs.
- **edg-backend** (`src/backend`, `src/driver`; the baseline and the proofs): after item 1: the node test over the
  front end's field lists (any declaration order, forward declarations; a cycle through a by-value member stays
  refused, M8), the predicates of a cycle created together, every reader key from "its own structure" to the link's
  pointee (`list_node_of`, `close_source`, `convert_list_sites`, `inserted_unfolds`, the measures,
  `settle_instance_measures`), item 2's holder argument; the refusals lifted last; the regeneration and the proofs.
  Your share: 1 verifier run (2 while the il-analyst is idle).
- **test-mutator** (`tests/`): about 40 files: the functions of (F) one by one (`folder_new`, `folder_add` by the
  folder's block site, `folder_wrap` with its written `CERASTES_FOLD`, `folder_dispose` and `items_dispose` calling
  each other, `main`); the two-structure form of the retired pin made, handed over and disposed; a cycle of three
  structures; `shelf` over a plain `entry` list, and a holder of a shelf list; each row of items 7, 8, 10, 12 for a
  link to another node with a twin failing for that reason at that line (a recursive call on the same instance:
  `termination`; a missing `items_dispose(i->next)`: leak; `folder_wrap` without its fold: the held row; a store into
  `items` that drops a list; two items sharing a sub-folder: the pair or sibling row as it applies); forward
  declarations in both orders; item 2: `tree_dispose(s->root)` through a holder (positive, also inside a loop over
  holders it declares) with twins (the holder's tree used after the call; the holder not a block site: refused or the
  row as it behaves), and the pins of item 2's refused forms (`a->s->root`, M8); the carried inner-loop copy positive
  and twin; F4. Header: "Pre-registered from record 0073 items ..., before any run". No runs until the build is in and
  the orchestrator gives you the runner; then once each, timed. Your share: 6 verifier runs.
- **lint-owner** (`scripts/lint_viper.py`, its tests and testdata): item 16 for Part C: a `PL_` body whose nested
  units name another `PL_` predicate (one per link, in member order, each the link's pointee predicate); a cycle among
  `PL_` predicates (admitted only among node predicates: a user's predicate in or nesting into the cycle stays
  refused); the folds with the empty instance and held row of another predicate; several units of different
  predicates right after one block site; `decreases PL_x(p)` on methods of a cycle through two predicates. Start from
  S59 (m) and (n)'s fixtures (positive identification; each rule with twins that stay refused); later anchor on the
  real emitted Viper. Your share: 1 verifier run; the lint over a whole regeneration runs alone, when the orchestrator
  says.

**Proofs before Commit 4** (edg-backend on the final build, against `build/m4.5f5/s3/base` or item 1's regeneration,
named at the go): `vprdiff`: no existing program's `.vpr` or map changes (F4's pin has no Viper); `rejections.py
--base`: only F4's pin and the messages that named Part C (each listed); the VIR self-test (only new cases and the
`owning_field_cycle_pair` flip); both lint commands 0 refused over the regeneration and the self-test (alone); the
lint's tests (`test_lint_viper.py`, `test_lint_mutate.py`, `test_viper_tokens.py`); `run_tests.py --check-headers`;
`scripts/format.sh --check`; the new tests once each; `viper_mutate.py` on the new must-fail tests (after the audits).
**Audit C** (90 minutes): no traversal can loop on a cycle of any length; a user's predicate still cannot join a
cycle; the unit of another predicate is guarded exactly as its own; texts name the right structure; item 2's holder
argument (in a loop, the site's closure after the call). **Audit CL** (45 minutes).
