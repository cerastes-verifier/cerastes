# Part P: Commit 5, payloads (record 0073 items 1, 2, 7, 8 and 12 for a payload) — shared briefing

Read with `build/m4.5f5/s3/briefings/common.md`; record 0073 (items 1, 2, 4, 7, 8, 12, 16 and the facts row S59 (p),
(c)); the plan's §5 "Part P" and §1's F5 and "Not built". Behind them: `internal/pending/m4.5f5/planning/cycles.md`
section 3 ("The payload") and its traps 1 and 5; `internal/pending/m4.5f5/planning/port.md` (E) (entries that each own
a record); spike S59 (p): `tests/viper-smoke/memory/s59_p_*.vpr` (the exact Viper, hand-written in the emitted style and
run by Silicon; report `build/m4.5f5/s1/il-analyst-s59b-report-1.md`). Part C's work (Commit 4) is the base: a node is
any structure on a cycle of owning pointer members; links to another node use the link's pointee predicate.

**Why.** A node may own, beside its links, one object that is not a node: a **payload** (record 0073 item 1): an
owning member whose pointee is one integer type (`bool`, an enumeration and `char` included) or a structure that is not
a node, has no owning or marked member and that a block site can cover today. The consumer (E): `struct record { int
id; int score; }; struct entry { CERASTES_OWNING struct entry *next; CERASTES_OWNING struct record *rec; int key; };`
with `entry_push`, `entry_pop` and `entries_dispose` (a loop that frees the record and the entry). Today a payload is
refused at the member, naming Part P.

**Settled (do not re-decide):**
- **Item 2 (the predicate):** per owning member in declaration order, a payload adds `p.m != null ==>` 0055's block
  clause of that leaf: its token and liveness at `write`, offset 0, its cells. `PredicateBody` carries the payloads as
  data.
- **Item 7 (stores):** a store into a payload member: 0055 item 4, unchanged.
- **Item 8 (folds, on demand and written):** after the links' rows, per payload `m`, under `a.m != null ==>`, its
  block's rows as a hand-over of an owning leaf has them (the whole allocation, offset 0, liveness, every cell has a
  value); per pair of payloads of one pointee type the sibling row `a.m1 == null || a.m1 != a.m2` (an assert consumes
  nothing, so two members that share a block would pass each one's rows); then the `fold`.
- **Item 12 (leaks):** a payload's token inside an instance is accounted for by that instance's row alone; an open
  node's payload is a top-level token.
- **Item 4 / "Not built":** a site whose structure has a payload or another non-node owning leaf beside a link leaf
  stays refused (M4.8): a node with a payload is handed over folded, never under `cerastes_owns_block(p)` of the node
  itself. M8: a payload whose structure has an owning or marked member, or anything but one integer or one plain
  structure; a marked owning member of a node. M4.6: a string payload (`CERASTES_OWNING char *name`, a counted block).
- **F5 (pre-approved):** `tests/memory/negative/own_list_reject_payload.c` retired (deleted in the working tree;
  replaced by tests whose forms now verify, and twins). Every message in `src/` that names Part P for a form Part P
  builds is lifted with it. A page sentence that turns false changes in Commit 5. Any other change to an existing test's
  verdict, an existing program's Viper or map, a self-test case or a lint case: STOP and report.
- **A payload on a mutual-cycle node** (Audit C's ask, parked for Part P): `build/m4.5f5/s3/partp-tests/memory/negative/
  own_nodes_reject_payload_beside_links.c` is today's refusal; in Part P it becomes a positive (a folder/item-style
  node with a payload) and a twin.

**By agent:**
- **edg-backend** (`src/backend`): the member rule (a node's owning member to a non-node: payload when its pointee is
  one integer type or a plain structure as item 1 says; every other pointee refused with its home), the payloads into
  `PredicateBody`, the refusal of a site over a node with a payload (M4.8); the payload's refusal lifted LAST; the
  regeneration and the proofs.
- **il-analyst** (`src/vir`, `src/viper`; the one holder of `lower.cpp`): API note first (as for Part C:
  `build/m4.5f5/s3/partp-api.md`); the payload clause in `predicate_decl`, the payload's rows in both folds, the
  sibling row between payloads of one type, the leak rows (item 12), `check.cpp`; self-test cases with twins.
- **test-mutator** (`tests/`): about 35 files: the functions of (E) one by one (`entry_push`, `entry_pop`,
  `entries_dispose`, `main`); an `int` payload and a structure payload, null and not; the loop that frees both, with
  twins (the record not freed, freed twice, shared by two entries, never written); two payloads of one node that share
  a block (the sibling row); a node with a payload under a block site (refused, M4.8); each refused pointee (a
  structure with an owning member, a `char *` string: M4.6, an array, a pointer to pointer: M8 or as the reader says);
  the parked mutual-cycle test; F5.
- **lint-owner** (`scripts/`): item 16 for the payload clause and its rows.

**Proofs before Commit 5** (as Commit 4's): vprdiff against Commit 4's regeneration (no existing program changes); 
`rejections.py --base` (only F5's pin and the messages that named Part P); the VIR self-test; the lint over the whole
regeneration and the self-test (alone); the lint's tests; check-headers; format; the new tests once each;
`viper_mutate.py` on the new must-fail tests after the audits. **Audit P** (60 minutes): the payload's liveness and
token cannot be held twice or dropped; a fold cannot hide an unwritten cell; the token inside an instance against every
leak row. **Audit PL** (45 minutes).
