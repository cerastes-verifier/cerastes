# M4.5e3 Quantifiers over structure members (five sessions, likely six): plan

Planned 2026-12-26, approved by the owner the same day. The planning's one commit is on the branch `m4.5e3`, cut
from `main` at `c29229d6fd`; nothing was committed to `main` (three orchestrators were live and two more sessions
sat in the main checkout).

## Context

**The row.** `plan.md` holds M4.5e3 as "moved to M8" (the re-plan of 2026-12-04, decision 2). The owner asked for
its plan on 2026-12-26: it comes back into M4 as a lane beside the live sessions. It was Part F of M4.5e1e2
(record 0064 item 14). Every form below is rejected today with a diagnostic (fail closed):
- **F1** under a `cerastes_forall` binder, a read through members of the indexed element (`p[i].x`, `p[i - 1].t.x`):
  F1a in contracts, F1b in loop invariants and `CERASTES_CHECK`s;
- **F2** an array member of scalars as the pointer argument of `cerastes_forall` and of a `pure` application
  (`p->a`, `s.a`);
- **F3** a global array as that argument in a contract (a loop invariant and a `check` take one today);
- **A1** a count that reads memory: `cerastes_forall(nonneg, s->items, s->top)` (question 248);
- **A2** `cerastes_old` of a member in a loop invariant: `p[k].y == cerastes_old(p[k].y)`.

**The owner's answers** (2026-12-26, the planning's dialog; `internal/questions.md`, "The planning of M4.5e3"):
**1950** spike S50 ran at planning, all four parts; **1951** A1 and A2 join the row; **1952** a member array of
structures as the argument, `pure` bodies over structures, matrices under a binder and a global or member named
inside `f` stay M8; **1953** session 1 starts after S15's session 2 and the pin move are in `main`; **the flips of
§2** are approved with this plan.

**What the planning found** (`internal/pending/m4.5e3/planning/`: `spikes.md` first; five read-only surveys of
`main` `c29229d6fd`: `survey-gates.md` (encoder, checker), `survey-lowering.md`, `survey-lint.md`,
`survey-tests.md`, `survey-branches.md`; `cold-read.md`, whose findings are repaired in this text):
- **S50:** members of one element can share **one binder with one trigger set per leaf**; with one set that holds
  both leaves a fact is not instantiated where one leaf's term stands. One ghost for two leaves lets a wrong
  contract's `f__wf` verify (kept as evidence); one ghost per leaf fails it. A loop with a two-leaf invariant, a
  `check` over a local array of structures, `old` of a leaf in a loop invariant, a member array in code, the count
  read from memory in a contract, a global array in a contract: all verify in 3 to 10 s, each twin fails at its
  own rows. All of it is hand-built Viper, not the lowering's text.
- **Traps** (`survey-lowering.md` §2; the old plan's eight all still hold): **1** `wf_hvq_` is keyed by (formal,
  state) and `hvq_name` has no path: two leaves would be one ghost (unsound); **2** `lower.cpp` 16799 reads
  `roots[…]->index`, the MEMBER NUMBER for a `MemberAddr` and 0 for a global: `p->a` would take another formal's
  ghost; **3** fact (c) compares state, formal and cell field only; **4** ten walkers compute or compare the class
  key, each matching only `Deref(ElemAddr(ForallArg, i ± c))`; **9** a member read `fq_binder_class` does not know
  falls back silently to class 0's binder in a loop invariant; **12** the "very place read" drop (`lower.cpp`
  16665, 16736) would frame every slot by one cell atom if a class read got a place key (unsound).
- **Two leaves of one element are two classes under today's key**, and the checker then refuses `!p[i].used ||
  p[i].v >= 0` and `p[i].x + p[i].y <= 10` (`check.cpp` 8369 to 8386): hence item 3.
- **The lint** (`survey-lint.md` §3): all new text is refused today at one regex (`lint_viper.py` 16423), but four
  rules re-parse the trigger and pass what they cannot read (H1); no rule ties a read in the body to its trigger
  (H2); `computed_loc_problem` reads only `loc(`'s second argument (H3); ghost names are checked by prefix (H6).
- **Sizes** (without tests): 2,700 to 4,900 lines of encoder, checker, lowering, lint and mutation classes, and
  earlier parts landed at 1.3 to 1.9 times their upper estimates: five sessions, likely six (the dialog said
  four, likely five; the cold read sized it again).

**Settled by the planner, for the owner's review** (`internal/questions.md` has each in full; each fails closed
or has no soundness content): **1954** slot classes with leaf paths (item 3); **1955** the ghost key (item 5);
**1956** fact (c) only between formals of one type; **1957** framing on the element slot (item 4); **1958** a
member read the binder does not index is built; **1959** leaves are `bool`, integer, enumeration, pointer;
**1960** F2's roots by T-A, the argument collapsed; **1961** `const` global arrays stay refused; **1962** F3 and
A1 are not for a `pure` function's own contract; **1963** the marked rule by the argument's root for the new
forms; **1964** A1 takes plain reads of non-pointer arguments, not used as an index or under `cerastes_old`;
**1965** A2 only where `cerastes_old(a[k])` is accepted today; **1966** question 416's stale texts go in the last
commit; **1967** record 0082, the branch, the base; **1968** the lint's hardening lands first, with Part K;
**1969** no false-alarm pin flips; **1970** a clause of more than 8 trigger sets is refused.

§3 is the rule text: the orchestrator files it as record 0082 before code (invariant 6); then the record wins,
and Commit R cuts items 1 to 12 from this file, leaving a pointer (later sessions read the record's items).

## 0. Start

- **The owner's command, once `main` holds S15's session 2 and the whole pin move** (answer 1953): `cd
  /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3 && claude --agent orchestrator --model opus
  --effort xhigh`, first message `M4.5e3, session 1, from Step 0
  (.claude/plans/m4-5e3-quantifiers-over-structure-members.md)`. Later sessions: the same with `session <n>`.
- **Step 0's first act:** `git -C <worktree> merge-base --is-ancestor m5b main` holds (if the branch is gone:
  the pin move's closing commit that the handoff names), and `main`'s `internal/handoff.md` says that S15's
  session 2 and the pin move are closed and in `main`. If either fails: say so and stop. Then **Merge M** (`main` into `m4.5e3`; a merge, never a rebase; a commit of its own), then the
  bootstrap.
- **Worktree** `.claude/worktrees/m4.5e3`, branch `m4.5e3` (made by the planning; no submodules, no build). `S =
  build/m4.5e3/s<n>`; builds under `flock build/m4.5e3/build.lock cmake --build build/cmake -j 12`; `regen_vpr.py
  -j 4`. Question numbers **1971 to 1999**; record **0082** (0079 MA A1, 0080 MA A2, 0081 M4.5e1f; if a branch has
  taken 0082 by Commit R, the next free number). Self-test cases: `src/viper/selftest_cases109.inc` (108 is
  M4.5e1f's, 106 and 107 S15's); the next free number at each later session's start.
- **Never `cd`** into a worktree: `git -C`, absolute paths. Other rows' session tools name their worktrees:
  edg-backend copies and re-points them into `S/tools/` (`memrun`, `snap.sh`, `proof.sh`, `boxcheck.sh` from
  `internal/pending/s15/s1/tools/`; the cut scripts by `internal/notes/process.md`). The planning's `tools/` are
  models (`gen.py` writes the fixtures, `sil.sh` runs one, `errs.py` names a failing row, `vac.py` plants probes).
  - **This workstation** (handoff §4) while another orchestrator is live: at most **6** verifier runs of ours and
    never more than 20 minus `pgrep -c java`; each batch inside a memory slice `e3` (`memrun`: 16 GB for the
    session, 10 GB a run); no local `check.sh`; a watchdog only if none runs.
  - **The old computer** (`mborland@192.168.1.167`, lane `~/cerastes-lanes/m4.5e3`): the Silicon sets, by handoff
    §4's rules (its load first, a memory limit, 12 runs over all workers).
  - **clang4:** the full check, lane `~/cerastes-e3`, container `e3-check` (`docker run --init --memory 160g`, 24
    jobs with the long tier); never beside another session's full check.
- **Read at start** (session 1: about 132 KB, of which this plan 55 and the handoff 62; from session 2 about
  110, §3's items being in the record): this plan; `internal/handoff.md` (§4 binds); record 0061 items 3, 6 and
  7 (`internal/decisions/0061-quantifiers.md` 120 to 157, 190 to 275; items 8 to 10, 277 to 323, from session
  3); record 0064 item 14 (1299 to 1311); from session 2 record 0082's items 1 to 5 and 11 and the items of
  the session's parts. To the
  briefings only: `internal/pending/m4.5e3/planning/` (`spikes.md`, the surveys, the cold read), 0061 items 4,
  11 and 12, 0062 items 4, 7 to 9, 0065 item 10, 0067, 0075 item 11, `tests/README.md`.
- **The pin move's rule for the encoder:** every constant read goes through `Encoder::kept_constant(a_constant_ptr,
  const a_source_position&)` before `constant_text` (an array bound, a count).
- **Fable** (1401): the `advisor` reads record 0082 before Commit R (session 1). One Fable audit in the session
  that cuts the commit: **Audit T** (Commit 2), **Audit B** (Commit 3), **Audit M** (Commit 6), **Audit C**
  (Commit 7). Every other round is Opus; `counsel` for the checkpoints (before each commit and each close).

## 1. Beside the live sessions (function level; lines of `c29229d6fd`, re-anchored by T-A)

By this row's start S15's session 2 and the pin move are in `main`. Live or planned beside it: S15's sessions 3
to 5, M4.5e1f's sessions 1 and 2, S18; MA A1 and A2 after M4.8 (their places: `internal/notes/ma.md` §2).

| File | The others (`survey-branches.md`) | M4.5e3 |
|---|---|---|
| `encode.cpp` | S15: `contract_element_address` (2003), **`element_base` (2608)**, **`member_array_decay` (3435)**, the `ro_*` and global readers, `call`; S18: `contract_type`, `contract_expr`, `walk_contract_attribute`; MA: `Encoder::call`, `stmk_asm` | `read_forall_function`, `contract_element_address` (2131 to 2148), `element_base` (2779 to 2787), `subscript_address`, `struct_range_carried`, `contract_struct_element_base_ok`, `forall_body_ok`, `forall_loop_body_ok`, `reject_named_array_in_contract`, `member_array_decay`, `application` (16336 to 16398, 16628 to 16660), `forall_base_ok`, `forall_site_read`, the walkers (27226, 27252, 27675, 27707, 27725), `old_element_in_quantifier`, `reject_marked_read`, `count_text` |
| `check.cpp`, `vir.cpp` | S15: `ro_k1`, `ro_walk`, 12958 to 13069; S18: `stmt()`'s `Unfold` case | `marked_reads`, `array_of_named`, `forall_loop_base`, `forall_shape`, `forall_classes_in`, `forall_first_class`, `forall_widened_read`, `forall_multi_class`, `forall_node`, the body whitelist (9754), the `Deref` rule (10148), `contract_struct_element`, `old_in_invariant`, `apply` (13931 to 14069); `vir.cpp`: `collect_quantified_formals`, `quantified_callee_offset` |
| `lower.cpp` | S15: **`contract_read` (16755 to 16779, 16852)**, **`wf_method` (39743, 39871 to 39875)**, `inv_deref` (ends 5 lines before `array_place_hit`), `loop()`, `call_atoms`, later `elem_leaf_perm`, `row_perm`, `mat_perm`; M4.5e1f: `call_atoms`, `array_copy_stmt`, session 2 `loop()` and **`range_row_amount`** (5 lines after `range_place_hit`); S18: `inserted_unfold`, `guarded_unfold` | `FqClass`, `FqRead`, `Fq`, `wf_hvq_`, `fq_base_formals`, `fq_collect`, `fq_binder_class`, `fq_ival`, `fq_slot`, `hvq_name`, `forall_expr`, `fq_loop_read`, `fq_check_rows`, `old_in_invariant`, `entry_range_places`, `inv_entry_read`, `contract_read` (16479 to 16551, 16623, 16677, 16794 to 16825), `inv_range_chain`, `inv_read_at`, `inv_interval_frame`, `inv_framing_any`, `is_named_array`, `named_array_name`, `apply_frame`, `apply_inv`, `apply_check`, `wf_keep_facts`, `wf_method`'s ghost facts (39893 to 40055); `params_witness` (36612) only by T-L's third outcome |
| `lint_viper.py` | M4.5e1f: `lint_least`, the amount grammar, **`lint_quantified_rows`**, `_string_call_problem`, `lint_offset_calls`; S15: the `ro_*` family, `lint_held_snapshots`, **`lint_witness_needs`**; S18: `chain_unfold_*` | `quantifier_problem`, `quantifier_antecedent_problem`, `quantifier_tie_problem`, `computed_loc_problem`, `wildcard_row_problem`, `marked_row_shape`, `method_atoms`, `WfContext`, `wf_fact_verdict`, `wf_assert_verdict`, `lint_ghost_domain*`, `classify_quantified_lines`, `app_guard_quantifier_problem`, `hva_fact_problem`, `lint_pf_quantified_framing`; a new leaf table; `witness_entries` only by T-L's third outcome |
| `lint_mutate.py` | S15 inside the `ro_*` slice; M4.5e1f outside every slice | new classes **before line 389** (beside `loop-test-dropped`), their family by the name prefix `fq-`, never appended at the end (`LEND_CLASSES` is open-ended) |
| `selftest.cpp`, `check.sh` 210 to 211, records | everyone appends | `selftest_cases109.inc` and its two lines; the floors: at a merge the sum; **record 0082's pointer lines at the END of records 0061 to 0065, never inside an item** (M4.5e1f edits 0061 line 98 and 0064 line 737) |

**Rules.** Before each cut edg-backend runs a trial merge against the tip of every live branch (`git merge-tree
--write-tree`): a conflict at an append point is noted for the merger; a conflict inside `contract_read`,
`wf_method`, `element_base`, `member_array_decay`, `lint_quantified_rows`, or beside `range_place_hit` or the
witness functions goes to `counsel` and is resolved at Merge M by this row's holder of the file, with the proofs
again; inside any other function body it is a stop. This row edits `lint_quantified_rows` only if T-L shows no
other way, in one hunk. Merge M again at each later session's start and before each full check; after one: the
build, a regeneration that differs only by what the merged session lists, the proofs again. A handoff conflict:
`main`'s text, with this row's passage put back.

## 2. Scope, with each form's consumer

**The consumers:** **(O)** the owner's request and answers 1951 and 1952; **(I8)** invariant 8.

| Form built | Part: commit, session | Consumer |
|---|---|---|
| The key everywhere, every gate shut: slot classes with leaf paths, ghosts by item 5, roots from the root node; the lint's hardening on today's text (items 3, 5, 11 (1), (2)) | K: 1, session 1 | O (F1 to F3 are unsound without it) |
| `p[i ± c].m…` under the binder in `requires` and `ensures`, `cerastes_old` of it in an `ensures`, the unindexed `p[r].m` and `p->m`; calls and returns (items 2 to 5) | F1a: 2, session 2 | O |
| The same in loop invariants and `check`s: a parameter's range, a local array of structures, a global array of structures (items 2, 4) | F1b: 3, session 3 | O |
| `cerastes_old(p[k].m)` in a loop invariant (item 9) | A2: 4, session 3 | O (1951) |
| A global array, of scalars or of structures, as the argument in a contract (item 7) | F3: 5, session 4 | O |
| A member array of scalars as the argument, in contracts and in code (items 6, 10) | F2: 6, session 4 | O |
| A count that reads memory (item 8) | A1: 7, session 5 | O (1951) |
| The lint's rules for each (item 11) | each part's | O (new text is not a licence) |
| `memory.adoc`, `annotations.adoc`, the tutorial's "Facts about structures in an array", `internal/encoding.md` | each part's; complete in D: 8, session 5 | I8, record 0049 item 4 |

**Not built (each pinned, its message naming M8; `internal/notes/m8.md` at the close):** 1952's forms and
`p[i].a[j]`; a loaded pointer as the pointer argument (`p->q`, `p->q->a`), `r->a` of the result, a by-value
structure parameter's `s.a` in a contract, `v[1].a`, `p->a + 1`, a global structure's `gs.a` unless T-A finds its
single read framed in that mode; `const` arrays (1961); a heap array of structures in a loop invariant (refused
today without a quantifier) and a heap structure's `p->a` in one (so
`struct_array_loop_malloc_fill_false_alarm.c` stays); for A1: a pointer argument that reads memory, an
application or `cerastes_old` as an argument, a memory-reading argument whose parameter `E` uses in an index or
under `cerastes_old`, or that a callee's quantified clause names, and any of it in a `pure` function's own
contract; pointer leaves under `cerastes_old` in a loop invariant and in a `check`; `cerastes_old` shapes other
than item 9's; fact (c) for member roots and globals; more than 8 trigger sets; the marked rule's category at an
offset root; **in a `check`, a guard that reads one member does not narrow the rows of the member behind it**
(`!p[i].used || p[i].v >= 0` asks `.v` initialized for every `i`: a false alarm, pinned).

**Flips (approved with this plan; any other `expect:` line, golden or VIR self-test expectation that would
change is a stop). Paths in `tests/memory/negative/`.**
- **F-1 (Commit 2):** `forall_reject_member_array_code.c`: the `expect:` row of L52 goes, a comment in its place.
- **F-2 (Commit 5):** `global_array_reject_expressions.c`: the rows of L52 and L57 go.
- **F-3 (Commit 6):** `forall_reject_member_array_code.c`: the rows of L23 and L35 go, and the file with them
  (question 404); `struct_array_reject_annotations.c`: the rows of L62 and L75 go. The pins' application rows
  (L75, and F-2's L57) only stop being rejected; their positives are written new, with a callee that has a
  `reads_range` contract (the pin's `pos` has none: its body would be `permission`, record 0062 item 9).
- **F-4 (Commit 7):** `forall_reject_argument_reads_memory.c` and `forall_reject_argument_cell_by_name.c` are
  retired; each program lives on as a new test whose outcome is pre-registered and corrected once by question
  160 (expected: `permission` at L15 for the first, whose `a[0]` is unframed at `n == 0`; `check` at L20 for the
  second). Self-test: `fq_rej_argument_reads_memory` (`selftest_cases31.inc` 1218) becomes a must-fail case
  with `permission` (its `a[0]` is unframed at `n == 0`), a positive under `1 <= n` beside it.
- **Stay, text only** (same tag, same line): `const_array_reject_pure_arg.c`, `const_array_reject_quantifier.c`,
  `forall_reject_base_loaded.c`, `forall_reject_old_argument.c`, `reject_pure_forall_argument_reads_memory.c`,
  the five `old_loop_forall_reject_*.c`, `forall_reject_e_global.c`, `ptr_spec_reject_quantifier_bases.c`,
  `ptr_spec_reject_apply_quantified_callee.c`, `reject_pure_struct_pointer_parameter.c`,
  `array_rows_param_depth3_reject_pure.c`; self-test `fql_rej_base_address_taken_pointer` (`cases32` 887),
  `e1e2e_rej_rowparam_of_a_pure_function` (`cases37` 916), `e1e2c1_mark_must_init_loop_pinned_fail` (`cases36`
  2052).
- **Self-test (Commit 2):** `e2c4b_rej_forall_struct_pointee` (`selftest_cases43.inc` 6000) becomes a positive
  or is re-pointed to a form that stays refused, by name in il-analyst-V's report (in Commit 1 its second
  message, "no element read", may go: text only). The case at 5974 (`g + 1` to a quantified callee) stays,
  text only, in Commit 5.
- **The lint's own tests** that pin a weakness item 11 closes (a trigger a rule could not read and passed; a
  ghost name accepted by its prefix) are rewritten, each named in the lint-owner's report.
- **V-0:** in every commit the Viper and the map of every program that exists at the baseline are
  byte-identical; the rejection corpus is identical in tag and line but for F-1 to F-4, and in raw text but for
  the texts T-F lists.

## 3. Record 0082 "Quantifiers over structure members, member arrays and global arrays": rule text

Amends 0061 items 1, 3, 4, 6 to 12; 0062 items 4, 7, 8; 0063 item 1; 0064 items 14 and 17; 0065 item 10.

**1. Scope:** §2's table and "Not built".

**2. A member read under the binder (F1).** `f` may take a pointer to a verified structure that 0064 item 2
accepts as a range's element. In `E`, `B[i ± c].m_1…m_k` (the bound variable's index on that parameter, then member
steps to a **leaf**: a `bool`, an integer, an enumeration or a pointer; no second index) is an element read with
the **leaf path** `m_1…m_k`. `B[e].m…` and `B->m…` whose index does not name the bound variable are accepted
where 0061 accepts `a[r]` and the site accepts the read outside a quantifier (not in a `check`: question 259). A
pointer leaf is refused in a `check` and under `cerastes_old` in a loop invariant, as a pointer element is today.
The argument is what 0061 item 3 and 0065 item 10 admit for a scalar element, and F2's and F3's.

**3. Slot classes (amends 0061 item 6).** A **slot class** is (argument, the argument's constant offset, `c`):
today's class. Its reads carry leaf paths (empty for a scalar element). One binder per slot class, as today; a
leaf's trigger term is its receiver `leaf_slot(X, q_j, path)` (`lower.cpp` 3514; for the empty path today's
`loc(block_of(X), q_j)`). **The user's clause** carries today's trigger sets with each binder's single term
replaced, in turn, by each of that binder's leaves' terms: one set per choice of one leaf per binder (and, in
`f__wf`, per state as 0061 item 7 has it today). **A row:** a row of a class whose paths are all empty is today's
text; a row of one leaf read (framing, bound, flag, marked) has its class's binder with that leaf's term, one
set per state the class reads that leaf in; any other row (an obligation of `E` over several leaves) has one
set per leaf of its class. A clause with every path empty is today's text, byte for byte. **The limit:** a
clause whose product of leaves per binder, counted as the method writes it (states not counted), is more than 8
is rejected at the site (`unsupported_annotation`, M8; the encoder's
diagnostic, `check.cpp`'s backstop). 0061 item 6's limits (questions 253, 255, 261) stand between slot classes;
reads of two leaves of one slot class are reads of one class. Every walker of the class key carries the path in
one commit (the ten of `survey-gates.md` §4). *Sound because* a trigger only restricts instantiation, each set
names every binder, and no set's instance yields a new slot (S50 (a)).

**4. Framing (amends 0061 items 7, 9, 10).** **A class read with an empty leaf path keeps today's framing, byte
for byte** (a structure atom's cells and scalar array parts included). For a class read of a non-empty leaf path
`π` through root `X`, a **site** is one leaf of a range atom over a structure type, one cell or array part of a
cell atom, or F3's block; it frames the read by its guard, today's test on the **element slot**
(`block_of(loc(block_of(X), q)) == block_of(B_site)` and the site's interval over `q`), and, decided statically,
its structure type and leaf being the read's; a site of another type or leaf gives no disjunct. No row recovers
a slot through `parent_of` under a binder. A class read never has a place key (the "very place read" drop cannot
apply). `B_site` is the address of the structure object (or first array slot) the site's leaf path starts from, not
the atom's root pointer. Marked sites frame no pre-state read; the marked rule of 0061 item 4 goes by the
argument's **root** for a member step (Commit 2) and for F2's arguments (Commit 6); an offset argument keeps
today's path. **Loops:** the framing `assert`s, the bound line (a named array) and the
flag line of 0061 item 9 per leaf read, against the loop's place of that leaf (the range place or the array
place per leaf), the block equality written; a place kind T-A does not list frames no leaf read. **A `check`:**
0061 item 10's rows per leaf read (null and liveness once per root; the bound; the marked rows of `v_T` and `d_T`
with `wildcard`; the flag row), then `E`'s obligations, then the fact.

**5. `f__wf` ghosts (amends 0061 item 7, 0062 item 8).** One ghost function per **(root, root path, leaf path,
state)**: the root a formal or a global, taken from the argument's root node and never from `Expr::index` (a
root of another kind is an internal error); the root path the member steps from the root to a member array (F2;
else empty); the leaf path the steps after the index. Its name spells all four injectively
(`hvq_<m>__<root>[_r<k>…][_m<k>…]_<pre|post>`; T-A fixes it); empty paths over a formal are today's name. Its
type is its leaf's. Facts: **(a)** per ghost, the leaf type's range; **(b)** a scalar ghost is tied only to the
ghost of the same root, root path, leaf path and state, at the slot `offset_of(root) + e` (root path empty) or
`e` (a member's or a global's block); **(c)** only between two formals of one pointer type with empty root
paths, for equal leaf paths and cell fields, under `block_of(p) == block_of(q)`; none for member roots and
globals; **(d)** the keep fact per ghost, under both atoms' guards, **over one named interval only:** for an
empty root path, a `reads_range` atom on that root whose element has the leaf, over its own slot interval (the
base offset included), or `reads(*p)`, over its one slot, each with its `ensures` partner (0061 item 7 (d) with
the leaf); for a member root, only a cell atom that holds the member (`reads(*p)`), over `0 <= s < N`; for a
global, `reads(g)`, over `0 <= s < N`; a range atom gives no fact for a member root. Every reader and writer of
`wf_hvq_`, `has_atom_field` and `formal_var` takes the key (`survey-lowering.md` §2). *Sound because* a ghost
stands for one family of locations (one leaf of the slots of one block) in one state, (a) to (d) are 0061 item
7's facts per family, each (d) over slots its atom holds on every path where both guards hold; the facts are
assumptions of `f__wf` and its rows assertions, so a fact left out only adds a false alarm. *Unsound:* two
families under one ghost (`a2_wf_shared_unsound_evidence.vpr`); a keep fact over slots no atom holds.

**6. A member array as the argument (F2; amends 0061 item 3, 0062 item 4, 0063 item 1).** The pointer argument
may be the decay of an array member of scalars reached by member steps only (no load, no index) from a bare
pointer parameter in a contract (`p->a`, `p->t.a`) and, in a loop invariant and a `check`, from a root the
site's mode frames a single read `X.a[e]` through today (T-A lists them: a local structure, a pointer variable
that is not address-taken). In VIR it is passed **collapsed**, as named arrays are, never as
`ElemAddr(MemberAddr, 0)`, which 0065's offset rules misread. Its block is the member's block term
(`arr_block_term`), its slots count from 0, its trigger `loc(<block term>, q_j)` (in code over the root's
variable; a bound local only where T-A finds a rule that needs a variable, the binding then carried by the
loop). The declared bound is a bound row in loops and `check`s (`out-of-bounds`). Its class has an empty leaf
path: in a contract it is framed as a scalar class read is today, by the cell atom's array part (`owns(*p)`,
`reads(*p)`); in a loop by that part's place. For an application, `apply_frame` admits **the array part of an
aggregate site** (its skip at 37845), for a member argument only, by the part's first slot and declared count.
`*a` of F2's or F3's argument (no index) is refused in every position, as `check.cpp` 8215 refuses it in code.

**7. A global array in a contract (F3).** A named global array that is not `const`, of scalars or of
structures, as the pointer argument of `cerastes_forall` and of a `pure` application in an ordinary function's
`requires` and `ensures`; not in a `pure` function's contract or body (the encoder refuses there by name: its
`loaded_read` and `value_reads_memory` skip quantifiers). Block `GB_g()`, slots from 0, framed by `owns(g)` and
`reads(g)`, ghosts rooted at the global.

**8. A count that reads memory (A1; amends 0061 item 3; question 248).** A trailing argument **whose parameter
is not a pointer** may read memory through reads the site's mode accepts outside a quantifier (`s->top`, `*n`,
`a[0]`, a global scalar): no application, no `cerastes_old`, no quantifier; **refused where `E` uses that
parameter in an index or under `cerastes_old`** (the lowering's places, fact (b) and `old`'s whole-chain rule
all rest on "an index reads no memory"), in the encoder and in `check.cpp`, each pinned. Only in an ordinary
function's `requires` and `ensures`, a loop invariant and a `check`: not in a `pure` function's own contract or
body, and an application's argument for a parameter that the callee's quantified clause names still reads no
memory (0062 item 7 unchanged). It is evaluated once, at the site, in the site's state (an `ensures`: the
post-state), outside the binder: its framing, bound and flag rows and 0010 item 11's are rows of the site before
the quantifier's, in evaluation order. Inside `E` the parameter stands for that value: the framed read in a
method's contract, at a call and at a return; the read's scalar ghost in `f__wf`; the guarded read in a loop
invariant, whose loop carries its place; **in a `check`, a fresh local bound to the value before the
quantifier's rows** (`fq_check_rows` drops heap-reading conjuncts from a row's reach). *Sound because* it is one
framed location's value in the site's state, the same the read has outside the quantifier, it does not depend on
the binder, and no place, tie or `old` is formed over it; an unframed read is reported by its own row.

**9. `cerastes_old` of a member in a loop invariant (A2; amends 0061 item 12 as record 0065 built it).** Under
the binder, `cerastes_old(B[k].m…)` of a `bool` or integer leaf where `cerastes_old(a[k])` is accepted today
(the same roots, the index the bound variable itself): the entry read of that leaf, Viper's unlabeled `old` of
the chain over the `requires` sites that have the leaf, with its framing line against them. Every other shape
stays refused.

**10. Applications (amends 0062 items 4, 7, 8).** A `pure` application's pointer argument that a callee atom
names may be F2's or F3's; its rows are 0062 item 7's against that block; the keep fact (iii) is not written for
such an argument. A quantified `requires` clause of the callee at such an argument (`collect_quantified_formals`,
`quantified_callee_offset`) is the quantifier it would be at the site, by T-A built or pinned. A `pure`
function's own parameters are unchanged.

**11. The lint (default deny; amends 0061 item 11, 0062 item 12, 0064 item 17).** (1) **One trigger parser**
serves every rule that reads a user quantifier; a rule that cannot read a trigger refuses. Admitted terms:
`loc(block_of(X), q)`, a leaf receiver over it, `loc(<member block term>, q)`, `loc(GB_g(), q)` and its leaf
receiver; several sets only as item 3's product over one binder list. (2) Every heap read under a binder **whose location names
the binder** is the trigger term of one of the clause's sets for that binder, at that leaf's value or flag
field; a read whose location names no binder is one the site admits (an unindexed read, an argument's read, a
callee's count), each form identified positively from the baseline corpus; `computed_loc_problem` reads every
argument of `loc(` and `member(`. (3) **A leaf table** (structure type
→ leaf path → cell field), its source by T-L. (4) Ghost names are parsed against the method's formals, the
globals and the table; facts (a) to (d) are checked per key by item 5, (d)'s interval against its atom; a tie
(b)'s scalar ghost has the tied ghost's leaf steps in its own name. (5) The framing, bound, flag and marked rows
of a leaf class are identified by shape, the `wildcard` row only as an `assert`. (6) A1's reads in `E` and A2's
`old(…)` are admitted by shape. Each rule with twins and a mutation class. **What the lint cannot check** (in
the record): that a tie (b)'s scalar ghost is the read of that root, root path and index; that a `__wf` row's
ghost is the one of the clause's read, unless T-L aligns the row with the method's clause.

**12. Categories and tags:** none new. A message names the read with its members ("in `f`: reads `p[i].x`
without owning it"); `count_text` prints a global or member argument instead of `...`.

**Step 0 tables** (an outcome outside a table is a stop).

**T-A (il-analyst-L, il-analyst-V, edg-backend; 60 min, read only).** Every function of §1's last column at the
base, with today's lines; each "by T-A" of items 4 to 10; item 5's name grammar; the place kinds that can frame
a leaf read; F2's roots per mode; whether a pointer leaf passes the value rules.

| Outcome | What is built |
|---|---|
| a site, walker or reader of the key that §1 and the surveys do not name | it joins Part K, listed in the record |
| a root or place kind whose single read is not framed today in that mode | not built: pinned, `m8.md` |
| the collapsed argument needs more than the six places `survey-gates.md` §6 names | `counsel`; the bound-local form if it is smaller |
| item 5's key cannot be made the only source of a ghost's name | stop |

**T-S (test-mutator with il-analyst-L; in the session of each part, before its code; the planning's `gen.py`
extended, the rows spelled as the lowering writes them at that base).** What S50 did not try: two slot classes
with members (`p[i].x <= p[i + 1].y`; two leaves on each side; the largest admitted product in `f__wf`); nested
steps; a `bool` and a pointer leaf; facts (c) and (d) per leaf, each with a wrong-contract twin; A2 over each
accepted root; A1 in a loop invariant whose body changes the count, and in a `check` through the bound local; a
marked root with a member step.

| Outcome | What is built |
|---|---|
| verifies under 30 s, its twin fails at its own row, every planted `assert false` is reported | built as written |
| a form does not verify or is slow | `counsel`; the form is pinned (M8) and the owner is told at the close |
| a wrong-contract twin verifies | **stop: unsound** (the owner at once) |

**T-L (lint-owner; 45 min read only, then on the first new text).** The rules of `survey-lint.md` §1 and §3
against the base; the leaf table's source (first choice: the leaf rows of the method's own atoms and places for
a root of that witnessed type; second: the `alloc_struct_` method where one exists); whether a `__wf` row can be
aligned with its clause; a battery (`S/tools/lint_battery.py`): a leaf swapped in a read, a trigger or a ghost
name; a path dropped from a name; a root swapped; a set dropped, merged or crossed between binders; facts (a) to
(d) each weakened, (d) over a wider interval or another atom; a framing row against another leaf's place; `D &&
false`; a `member(X, q0)` receiver.

| Outcome | What is built |
|---|---|
| the base lint refuses a new line | the rule that refused admits exactly the new form |
| a mutant lints clean and changes what Silicon proves | **blocking:** a rule, or a stop |
| a hardening rule refuses text of the baseline corpus | the rule admits that form by positive identification; never a looser rule |
| no source gives the table for a file the corpus holds | the lowering names the leaves on the head line beside the type witness, only in a file with a leaf class; the lint checks it against every leaf row of that type |

**T-F (test-mutator; on the frozen base, before each part's code).** The rows of the rejection corpus, and the
VIR self-test's rejection cases, whose text is a diagnostic the part lifts or re-words (`survey-tests.md` §1,
`survey-gates.md` §5).

| Outcome | What happens |
|---|---|
| the rows and cases are §2's flips, and the text-only list is §2's | approved; the lists go into the record |
| any other row or case would change tag, line or outcome | one question to the owner before that part's code |

## 4. The sessions

Every part: il-analyst-L works in proved sub-steps (build `-Werror`, `scripts/format.sh --check`, self-test 0
problems, regeneration byte-identical for the baseline's programs). **Proofs before each cut** (one assembled
tree): V-0; T-F's lists; the self-test (changed cases = §2's and the new), new and changed cases through
Silicon; both lint commands, 0 refused; the lint's three test scripts; the new tests once on both modes, timed;
`run_tests.py --check-headers`; `scripts/build_docs.sh`, `check_doc_examples.py`; the trial merges. After each
commit its mutation lane (`viper_mutate.py` on the new must-fail tests, own `--vpr-dir`) runs in the background.
Never start a part after a compaction. A part not reached opens the next session.

**Session 1: Step 0, Commit R, Commit 1 (Part K).** Hours: Merge M, the bootstrap and the baseline by 1.5; Step
0 by 3; Commit R by 4; Commit 1's snapshot by 7.5; its audits back by 9; Commit 1 by 9.5; then the check.
- **Step 0.** *edg-backend:* submodules with `--reference`, `scripts/bootstrap.sh`, `S/tools/`, the frozen base
  (README last), the baseline in `S/base/` (the self-test and its lint, `regen_vpr.py`, the corpus lint,
  `rejections.py` with raw texts), the trial merges. *The il-analysts:* T-A. *lint-owner:* T-L's reading.
  *test-mutator:* T-F for every part; T-S for F1a; F1a's tests pre-registered, each rejected on the frozen base.
- **Commit R** (documents; the advisor's read first). Record 0082 from §3 with the tables' results; one dated
  pointer line at the end of records 0061 to 0065; §3's items 1 to 12 cut from this plan (the tables stay).
- **Commit 1: Part K, no gate opened anywhere** (so V-0 and an unchanged self-test cover all of it).
  *il-analyst-L:* the slot class with leaf paths in `FqClass`, `fq_collect`, `fq_binder_class`; item 5's key in
  `wf_hvq_`, `hvq_name` and facts (a) to (d); the root from the root node, an internal error for any other kind
  (traps 1 to 3, 9, 12). *il-analyst-V:* `check.cpp`'s walkers with the path, `forall_multi_class` by slot
  class. *edg-backend:* the encoder's five walkers with the path. **The marked rule is not Part K's** (by root
  it would change today's outcome for an offset argument: 1963). *lint-owner:* item 11 (1), (2) and the name
  parsing of (4) **on today's text**, with twins, `fq-*` mutation classes and the battery's mutants of
  existing files; **the hardened lint runs over the whole baseline corpus before the snapshot** (the forms most
  at risk: flag lines, rows with a callee's count or an argument's read under the binder, clauses with one
  trigger set per state, a loop view's rows; T-L's third outcome). **Audit K (Opus, 60 min):** a gate that
  moved; a reader of the key left on the old one; a path-empty case whose text or verdict could change. **Audit
  L (Opus, 60 min; the base lint as oracle):** text the hardened lint admits that the base refused; H1 to H3
  and H6 closed on today's forms. **Split point.**

**Session 2: Commit 2 (F1a).** *il-analyst-L:* receivers and trigger sets by item 3 (`forall_expr`'s
`trigger_of`); `contract_read`'s class branch and structure-element branch, item 4's rule for a non-empty leaf
path, the `f__wf` branch, calls and returns. *il-analyst-V:* the contract gates of `check.cpp` (the whitelist,
the `Deref` rule, `contract_struct_element`), `marked_reads` by root for a member step, the 8-set backstop; `selftest_cases109.inc`: about 30 cases
`fqm_*` (two leaves under one binder; a non-formal root loud, as a case only if the self-test reaches the lowering
past the checker, else by Audit T's reading; two slot classes with members; `old` in an
`ensures`; an unindexed member read; a leaf framed by another type's site: unframed; each verifying case with a
twin); §2's self-test flips. *edg-backend:* the contract gates last (`read_forall_function`,
`contract_element_address`, `contract_struct_element_base_ok`, `forall_body_ok`), `reject_marked_read` by root
for a member step, the 8-set diagnostic; loops
and `check`s still refuse with their own text; `internal/encoding.md`; the floors. *lint-owner:* item 11 (1)'s
leaf terms, (3), (4) and the contract rows of (5). *test-mutator:* F-1; `tests/memory/forall_struct_*.c` (cap
18), both modes: two leaves in one body (a guard that reads memory; arithmetic over two members), a caller that
establishes a clause and one that uses it through one leaf, `p[i ± 1].x`, nested steps, `old` in an `ensures`,
an unindexed read, a `bool` and a pointer leaf; twins each at its own row: a wrong value (`postcondition`), an
unframed read (`permission`), a callee's clause not met (`precondition`), an alias through another type, **a
contract whose obligation holds only if two leaves were one ghost** (must fail); the pins that stay. *The
orchestrator:* the pages' F1a paragraphs. **Audit T (Fable, `xhigh`, 120 min):** a wrong contract that verifies
through a shared, mis-rooted or mis-typed ghost, or through a fact (a) to (d) that relates two families or holds
over slots no atom holds; a class read framed by a site of another leaf, type or block; a trigger set that
leaves a binder free; a walker that still merges two paths or two slots; the marked rule; a call's rows; that
loops, `check`s, member and global arguments still refuse. **Audit TL (Opus, 60 min):** text the lint now admits
that is not item 11's; H7, H9; the battery's survivors.

**Session 3: Commit 3 (F1b), Commit 4 (A2).** *il-analyst-L:* `fq_loop_read`, `fq_check_rows`, the `inv_*`
exclusions by item 4 for a non-empty leaf path, the places of a leaf (T-A's list); then `old_in_invariant`,
`entry_range_places`, `inv_entry_read` per leaf. *il-analyst-V:* the loop and `check` rules of `check.cpp`,
`old_in_invariant`; cases `fqm_loop_*`, `fqm_old_*`. *edg-backend:* `element_base`, `subscript_address`,
`struct_range_carried` (a `ForallArg` resolved to the site's argument first), `forall_loop_body_ok`,
`old_element_in_quantifier`. *lint-owner:* item 11 (5) for loops and `check`s, (6) for `old`. *test-mutator:*
T-S for both parts; `forall_struct_loop_*`, `forall_struct_check_*` (cap 16): a fill over a parameter's range
and over a local array with its invariant, a search, `max_index` by a member, a `check` after writes; twins
`invariant-entry`, `invariant-preserved`, `uninitialized`, `out-of-bounds`, `permission`; the pin of the
`check` guard limit; the positives beside `array_struct_loop_keep_false_alarm.c` and
`range_struct_loop_keep_false_alarm.c`; `forall_struct_old_loop_*` (cap 8). *The orchestrator:* the tutorial's
section (a fill over structures that keeps the other member). **Audit B (Fable, 120 min, on F1b):** an invariant
that survives a write to the leaf it reads; a leaf read framed by another leaf's place or another loop's; a
missing bound or flag line; class 0's binder under a second class's read; a `check`'s rows over the wrong
reach. **Audit O (Opus, 60 min, on A2):** the entry read against a parameter the function assigns; a leaf's
entry value framed by another leaf's `requires` site; a pointer leaf let through. **Audit BL (Opus).**

**Session 4: Commit 5 (F3), Commit 6 (F2).** *edg-backend:* `reject_named_array_in_contract` (lifted for a
global in an ordinary function's contract and for a member of scalars), `member_array_decay` (the collapsed
form), `application`, `forall_base_ok`, `forall_site_read`; an explicit refusal of a `const` array and of a
`pure` function's contract at today's tag and line. *il-analyst-L:* the global's block term and ghosts; then
the member's block term in contracts, its place in loops, the bound row (`is_named_array`, `named_array_name`:
a null `var` today), `fq_base_formals` for a member chain's root (trap 13), `apply_frame`, `apply_inv`,
`apply_check`, `wf_keep_facts`. *il-analyst-V:* `array_of_named`, `forall_shape`, `apply`, `vir.cpp`'s two
functions; cases `fqg_*`, `fqa_*`. *lint-owner:* the block-term and `GB_g()` triggers, the antecedent's index
over a block from 0, ghosts of a global and of a member place, `hva_fact_problem`. *test-mutator:* T-S; F-2,
F-3; `forall_global_contract_*`, `forall_member_*`, `pure_member_*`, `pure_global_contract_*` (cap 24): `(f,
p->a, 4)` under `owns(*p)` and under `reads(*p)`, `(f, s.a, 4)` in a `check` and an invariant, `sum(p->a, 4)`
in an `ensures`, `first(g, 4)` in a `requires`, each callee with its own `reads_range`; twins `precondition`,
`permission`, past the bound `out-of-bounds`; a member array of another structure of the same layout
(unframed); the pins that stay. **Audit M (Fable, 120 min, on Commit 6):** an argument that is not a formal
taking a formal's ghost or ties; two structures' member arrays under one ghost; a keep fact from a range atom;
a member or global argument read without its atom or past its bound; a callee's `requires` not discharged; the
forms that must stay refused (`const`, `pure` contracts, `p->q->a`, a member of structures). **Audit G (Opus, 60 min,
on Commit 5):** a global taking a formal's ghost; a global read without its atom; the keep fact over
`reads(g)`; `const` arrays and `pure` contracts still refused. **Audit ML (Opus).**

**Session 5: Commit 7 (A1), Commit 8 (Part D), the row's close.** *edg-backend:* `forall_site_read`'s argument
rule (28036) by item 8: the parameter's uses in `E` (an index, under `cerastes_old`), the `pure` refusal, its
text split for what stays. *il-analyst-L:* the argument's rows before the quantifier in each mode, its value in
`E`, the bound local in a `check`, its ghost in `f__wf`. *il-analyst-V:* `forall_node`'s argument rules, the
backstop of the index and `old` refusals. *lint-owner:* item 11 (6). *test-mutator:* T-S; F-4;
`forall_argument_reads_*` (cap 14): the count from a member in a `requires`, an `ensures` (post-state), a loop
invariant whose body changes it, a `check`; `push` and `pop` on a structure with its count; twins: an unframed
argument (`permission`), an uninitialized one, a count changed between entry and return with the `ensures`
written for the old one (`postcondition`); pins: the parameter as an index, under `cerastes_old`, in a `pure`
contract, at a quantified callee. **Audit C (Fable, 90 min):** the argument read in a state other than the
site's; a place, tie or `old` formed over it; an unframed or stale value that proves a clause; the `check`'s
local read before a write. **Part D:** the pages complete (`memory.adoc`'s four not-yet passages,
`annotations.adoc`'s `forall` and argument rules, the tutorial's "What is next"), the stale texts of 416
re-pointed (`survey-gates.md` §5), `m8.md`. **Audit P (Opus: the pages against the tool).**

**Every session's close.** Merge M if `main` moved. **One joint check is proposed first** to a session that
closes the same day (the owner's rule of 2026-12-24); else `CERASTES_LONG=1 scripts/check.sh` once on clang4.
Red: one targeted fix (a 30-minute re-read if it touches `src/`) and one more run; red only on time limits under
load: those files alone, said plainly; still red: the owner. Then by `.claude/agents/orchestrator.md`, "Closing
the session": "As built" under record 0082; `plan.md` (sessions used against 5); `internal/notes/m8.md`;
`internal/questions.md` (from 1971); `internal/status.md`; `internal/handoff.md` (`main`'s text as merged, this
row's passage, the next session's start, the owner's `git -C /home/matt/Documents/cerastes/cerastes merge
--ff-only m4.5e3`); the cleanup on all three machines.

**Split points:** after each commit. At ten sessions the next step is a question to the owner (twice the plan).

## 5. The time rule (fixed before the numbers)

No existing program's Viper changes (V-0), so only new tests are timed: each at its first run, alone, on the
machine its set runs on. Over 60 s: `tests/long/` with a short twin and a limit by record 0057 item 5. A form
whose smallest program passes 120 s: `counsel`, then pinned (M8) and told to the owner at the close.

## 6. Ensemble

The orchestrator (Opus `xhigh`: record 0082, the pages and the tutorial, each briefing at spawn, every commit,
Merge M, `S/orchestrator-state.md`); the soundness-auditor (a fresh instance per round; Fable for Audits T, B, M
and C, `model: opus` for the others and every re-read); the `advisor` once (Commit R); `counsel` for the
checkpoints and, called by them, for the Sonnet agents (three calls a part each). Sonnet agents with disjoint
files:
- **il-analyst-L:** `src/vir/lower.cpp`, `src/vir/lowered.h`, `src/viper/emit.cpp`. Replaced from its state file
  at about 350k tokens; a fresh instance per part.
- **il-analyst-V:** `src/vir/check.cpp`, `src/vir/vir.h`, `src/vir/vir.cpp`, `src/viper/selftest_cases109.inc`
  (later numbers), `selftest.cpp`'s two lines, the self-test cases §2 names.
- **edg-backend:** `src/backend/encode.cpp`, the build, the baseline, the frozen binaries per proof, `S/tools/`,
  the proofs, the trial merges, `scripts/check.sh`'s floors, `internal/encoding.md`, the lanes and the full
  check. A change to `src/driver`, the fork or vlibc that seems needed is a stop.
- **test-mutator:** `tests/`, the doc examples, the flips, T-S, T-F, the Silicon sets, the count pins of
  `scripts/test_run_tests.py`, the mutation lane.
- **lint-owner** (a test-mutator instance): `scripts/lint_viper.py`, `scripts/lint_mutate.py`, their tests,
  `scripts/testdata/`, `S/tools/lint_battery.py`.

Shares of the 6 local runs: test-mutator 3, edg-backend 1, the il-analysts and the lint-owner 1, an auditor 1
for its time box; the Silicon sets on the old computer. One `run_tests.py` runner at a time. Agents hand back at
most 40 lines with the path of the full report (`S/<role>-report-<k>.md`), keep a state file, use absolute
paths, write scratch only under their own directory, and stop every process they start. Every lint rule is
briefed as positive identification. Auditors get the snapshot's audit worktree, `spikes.md` and the surveys.

## 7. Test budget

| Run | When | Expected |
|---|---|---|
| the baseline (self-test and its lint, `regen_vpr.py`, the corpus lint, `rejections.py` with raw texts) | Step 0; after each Merge M | recorded |
| T-S's fixtures (one Silicon run each, and its probes) | before each part's code | by its table |
| the part's new tests on the frozen base | before each part's code | each rejected, as today |
| each sub-step's build, self-test and regeneration (no Silicon) | every part | V-0 |
| the new and changed self-test cases through Silicon | before each commit | each at its expectation |
| the new tests once on both modes, timed | before each commit, on a build no queued fix replaces | as written; §5 |
| the lint's three test scripts and T-L's battery | before each commit that changes the lint | pass; each mutant by T-L |
| an auditor's probes, in its time box and share | each audit | reported |
| `viper_mutate.py` on the new must-fail tests | after each commit, in the background | each new row killed |
| `scripts/build_docs.sh`, `check_doc_examples.py --html build/doc` | before a commit that changes a page | clean |
| `CERASTES_LONG=1 scripts/check.sh` (or the joint check) | once a session, after the last code change | green |

No other run.

## 8. Questions, stop rules, acceptance, verification

Settled before the sessions: 1950 to 1970 (Context). A question goes to `counsel` first; one that blocks a
commit or a part goes to the owner at once by the handoff's §4 (a push notification, the question in text, the
15-minute timer; never the question dialog). **Stop and ask:** an outcome outside a table of §3; an `expect:`
line, golden or self-test expectation outside §2's flips; a Viper or map change of an existing program (V-0);
**a wrong program or a wrong contract that verifies** (the owner at once); a ghost shared by two families; any
`inhale`, `assume`, axiom, new domain or trusted row; a need to edit `src/driver`, the fork or vlibc; a
trial-merge conflict inside a function body other than §1's; anything of another session's. A finding that
fails closed and is still open after three rounds is pinned with a home and committed.

**Acceptance, per commit.** **R:** the advisor's read. **1:** V-0 with an unchanged self-test; the hardened lint
admits the corpus and refuses the battery's blocking mutants; Audits K and L passed. **2:** the program of
`forall_reject_member_array_code.c` L52 verifies as a positive; two members of one element in one body verify
with a guard that reads memory and with arithmetic; the shared-ghost twin fails; T-F exact; Audits T and TL
passed. **3, 4:** a fill over structures with its quantified invariant verifies over a parameter's range and a
local array; a loop that writes `.x` proves `p[k].y == cerastes_old(p[k].y)`; Audits B, O and BL passed. **5, 6:**
F-2's and F-3's quantifier rows verify as positives, the application forms through callees with a contract;
every "Not built" form of items 6 and 7 is pinned; Audits G, M and ML passed. **7, 8:** a structure with its
own count is specified and verified with `push` and `pop`; every refusal of item 8 is pinned; the pages say
what is accepted and what is not, every example a test; no text names "Part F"; the row leaves `plan.md`'s
scope table for `internal/notes/done.md`. Each session: the full check green, or joined and named as owed.

**Verification, end to end:** `build/cerastes verify tests/memory/forall_struct_two_leaves.c --keep-vpr`
verifies in both modes, and the kept Viper shows one `forall q0` with the trigger sets `{ loc(member(loc(
block_of(p_p__0), q0), 0), 0) } { loc(member(loc(block_of(p_p__0), q0), 1), 0) }` and, in `f__wf`, two ghost
functions whose names differ in `_m0` and `_m1`; `build/cerastes verify` on the tutorial's fill prints
`verified`; `python3 scripts/run_tests.py tests/memory/forall_struct_*.c tests/memory/negative/forall_struct_*.c
tests/memory/forall_member_*.c tests/memory/forall_global_contract_*.c tests/memory/forall_argument_reads_*.c`
passes; the regeneration of the baseline's programs is byte-identical; `python3 scripts/lint_viper.py` refuses a
kept file after one `_m0` in a ghost's name is edited to `_m1`; `CERASTES_LONG=1 scripts/check.sh` ends "all
green".

## 9. What the planning session leaves (documents only, nothing pushed)

One commit on the branch `m4.5e3` (worktree `.claude/worktrees/m4.5e3`), **not on `main`**:
- this plan, as `.claude/plans/m4-5e3-quantifiers-over-structure-members.md`;
- `internal/pending/m4.5e3/planning/`: `spikes.md`, the fixtures with their outputs (`fx/`, `vac/`, `marked/`),
  `tools/`, the five surveys, `cold-read.md` with the list of repairs;
- `internal/questions.md`, "The planning of M4.5e3" (1950 to 1970), before "The CI side session";
- `internal/notes/m8.md`: the three blocks on M4.5e3 (the two from the handoff and the old `plan.md` row) cut to
  one pointer at this plan; the forms of §2's "Not built" stay M8's;
- `plan.md`: M4.5e3 out of the "Moved to M8" sentence and into the scope table (planned, 5 (6), record 0082);
- `internal/handoff.md`: one paragraph in §3, "M4.5e3 Quantifiers over structure members" (the start and its
  condition, 1950 to 1999, record 0082, `selftest_cases109.inc`); the row's only passage there;
- `internal/status.md`: the planning's entry, with the start-up reading as measured.
The handoff is not rewritten (three live sessions rewrite it at their closes). Nothing of `m5b`, `s15`,
`m4.5e1f`, `s18`, the main checkout or their worktrees is touched; no file of `src/`, `tests/` or `scripts/`.
