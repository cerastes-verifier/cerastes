# T-L: the lint's reading (lint-owner, session 1, at `104d615009`)

`L` = `scripts/lint_viper.py`. Line numbers are today's. Probes: `lint-owner/probe_holes.py`, `probe_more.py` (`.out` beside each).

## 1. Every rule that reads a user quantifier's trigger or a ghost name

| Rule (`L`) | What it reads | On one it cannot read | To the one parser? |
|---|---|---|---|
| `quantifier_problem` 16404 | trigger: user regex 16430; `f__wf` 16434 `IDENT(IDENT)` with the name in the ghost domain (the name itself is not parsed) | **refuses** | yes: it owns the parser |
| `quantifier_antecedent_problem` 16508 | roots by regex 16520 | **passes** (`return None`, 16524). Unreachable today (16430 refuses first) | yes; refuse |
| `quantifier_tie_problem` 16550 | roots by regex 16563 (user and ghost) | **passes** at 16574 (a binder with no root), 16578, 16582, **16594 (index not of the known form). 16594 is reachable today** in `assert`/`invariant`/`f__wf` rows (probe: index `q0` or `q0 - 0` is admitted; `requires`/`ensures` are pinned by the antecedent rule) | yes; see R5 |
| `wildcard_row_problem` 16664 (via `marked_row_shape` 16164, `user_wildcard_row` 17753) | regex 16673 | refuses | yes |
| `lint_pf_quantified_framing` 20274 | regex 20316; read regex 20321 | **passes** (`continue`, 20321-20322), both. Unreachable today (clauses there already passed 16430) | yes; refuse |
| `method_atoms` 16941 | read regex 16953 `loc(block_of(X), ..).v_` | no atom, so facts are refused (closed) | no (not a trigger); later the leaf table |
| `_reads_as_markers` 17558, `app_guard_quantifier_problem` 17573, `_callee_quantifier` 20512 (20538-20541) | membership ternaries over `loc(block_of(p), q<j>).v_` | the text stays unsubstituted and the equality fails (closed); the field is discarded | no |
| `WfContext.hvq` 16924 (`HVQ_TAIL_RE` 16352) | strips `hvq_<method>__`, then `(.+)_(pre or post)` | None: fact refused. `(.+)` takes any root and path | yes: name parser |
| `wf_fact_verdict` 17101 (`fields_of`, `atoms_of`) | ghost by `ctx.hvq`; the root must have atoms | refuses | name parser only |
| `lint_ghost_domain_use` 17432 | **prefix only** 17465 | admits any suffix (H6) | yes: name parser |
| `loop_clause_scopes` 17492, `loop_prior_verdict` 16707, `contract_line_verdict` 16752, `wf_assert_verdict` 17273, `negated_ensures_problem` 16831, `classify_quantified_lines` 17665, `pf_infos` ~19453 | through `parse_quantifier`/`quantifier_problem` | refuse | covered |

H1 on today's text: one reachable hole (16594); the others only become live when 16430 widens. H6: the ghost root is pinned
only where a fact needs atoms for it, or where the tie rule can read the row's index (battery: every renamed ghost in the
fixtures is refused by fact (a); the hand probe `hvq_f__4__zz` in a row with a bare-`q0` index is admitted).

## 2. H2 and H3: text that passes today and should not

Run through `quantifier_problem`, with and without the exact antecedent; all **ADMITTED** (`R` = the type range over
`p_a__0`, `S` = `loc(block_of(p_a__0), q0)`, clause `forall q0: Int :: { S } (R) ==> E`):

- H2 other root: `E` = `(loc(block_of(p_b__1), q0).v_int >= 0)`
- H2 other field: `(loc(block_of(p_a__0), q0).v_uint >= 0)`
- H2 other slot: `(loc(member(p_a__0, 1), q0).v_int >= 0)`; `(loc(GB_g(), q0).v_int >= 0)`
- H2 leaf receiver of another root: `(loc(member(loc(block_of(p_b__1), q0), 0), 0).v_int >= 0)`
- H2 binders crossed: two binders, `loc(block_of(p_a__0), q1).v_int >= loc(block_of(p_b__1), q0).v_int`
- H3 `(loc(member(p_a__0, q0), 0).v_int >= 0)`, `member(p_a__0, (q0 + 1))`, `loc(member(loc(S), 1), 0)`
- Controls refused: `loc(block_of(p_a__0), (q0 + 1))`; the `parent_of` rebuild (its outer `loc` has `q0` in argument 2).

At file level (battery, fixtures): every body-read mutant in `requires`, `ensures` and `invariant` lints clean, bar those a
fact rule happens to catch; in `assert` rows the few refusals are incidental (the `wildcard` rules).

**Also admitted, not in item 11's list:** `(R && false) ==> E` in an `assert`, `invariant` and `f__wf` `assert` row (refused
in `requires`/`ensures` and in facts). It makes the row vacuous, so it changes what Silicon proves (T-L outcome 2).

## 5. `witness_entries` and `lint_quantified_rows`

**No edit of either** for parts (1), (2), (4): the rules live in `quantifier_problem`, `computed_loc_problem`,
`wildcard_row_problem`, `WfContext.hvq`, `lint_ghost_domain_use`, `lint_pf_quantified_framing`; `lint_quantified_rows`
only consumes `classify_quantified_lines`' verdicts. The later leaf table is a new function that calls `witness_entries`.
Only T-L's third outcome would need a new head-comment reader; it would be a comment token of its own before
`cerastes:struct-types` (`witness_on_line` 21192 takes every word after that token), with its own shape rule.

**Where M4.5e1f meets this** (its diff from `c29229d6fd`, commit `625f0fa821` plus uncommitted, read only):
`member_sarr_global_places`/new `element_row_at_offset`, `_offset_callee_ranges`, `lint_offset_calls`,
`_application_rows_removed`, `lint_offset_loops`, one call inside `lint_quantified_rows` (the `index_row_problem` call),
`lint_vpr`/`_lint_vpr_once` and `lint_least` (it blanks its lines before the other rules read). **No function of ours is
among them.**

## 3. The forms the hardened rules must admit (full list: `lint-owner/forms.md`)

`S/base/vpr`: 17738 files, 1062 with a user quantifier. 36 trigger shapes (27685 occurrences), 22 shapes of a read under a binder
(19167, **all** the trigger term itself), 4 shapes of a read naming no binder (74; only `loc(block_of(X), offset_of(X) + E).v_T`/`.d_T`),
ghost names: 11 shapes, every `hvq_` is `hvq_<method>__<a Ref formal of the __wf method>_<pre|post>` (4791 of 4791; `fnptr_ext_<k>`
is a `<method>` with no `__N` of its own). No `member(` or `pf_` term names a binder. Beside the trigger term, the only address terms that do:
`loc(block_of(X), q)` in an `f__wf` row, X the root of q's ghost (34063, the framing slot), and 4 `loc(block_of(hvq(s)), offset_of(hvq(s)))`
(fact (a) of a pointer element, which `wf_fact_verdict` pins itself). At-risk forms of the briefing, all covered: flag reads `.d_T`
(trigger term), app-guard reads (trigger term), per-state sets in `f__wf` (32 rows `{post} {pre}`), doubled alias sets in facts, loop rows.
Index of the type range: the tie rule reads it in every one of 10306 user rows and 10775 `f__wf` rows. One element suffix per term per
quantifier: 11298 of 11298.

## 4. The leaf table's source, and aligning a `__wf` row

`lint-owner/leaves.md`. Per (file, structure type of a witnessed formal), 6799 pairs:

| leaf rows | `alloc_struct_` | pairs |
|---|---|---|
| yes | no | 5368 (79%) |
| yes | yes | 815 |
| no | yes | 42 |
| **no** | **no** | **574, in 539 files** |

- First choice: the rows of the type **anywhere in the file** (any method, any root of that witnessed type), with a clash refused;
  `alloc_struct_` a cross-check, not the second source (it is there for 13% of pairs). The count of "rows" is an upper bound: it shows
  one leaf row of the type, not that every leaf has one.
- **Neither happens**, and with a leaf class it will matter: a program whose contract holds no atom of the type (the `permission` twin) over
  a structure without an array member has no table, so a table-requiring lint refuses its Viper before Silicon sees it. T-L's third outcome
  (the lowering names the leaves on the head line) looks needed **from session 2** (not session 1: no leaf class today). No leaf
  class exists in today's corpus, so this is inferred from the sources, not observed on one.
- **A `__wf` row cannot be aligned with its clause** by positive identification. Candidates = `requires`/`ensures` quantifiers of the method
  whose `D` is contained in the row's and whose roots cover it: exactly one for 3424 rows, none for 4517, several for 386. The map points at
  the function, not at the clause. So the rows are tied to their own trigger ghost (closure rule + tie rule), not to the clause: **what the
  lint cannot check** = the row's state (`_pre` for `_post`), and, once there are leaves, a sibling leaf used consistently.

## 6. The hardening (session 1, today's text only)

### 6.1 One parser, positive
- `parse_ghost_name(name, method, ref_formals) -> (root, state) | None`: exactly `hvq_<method>__<root>_<pre|post>`, `<root>` one of the
  `Ref` formals of `<method>__wf`. Nothing between root and state: `_r<k>`, `_m<k>` are refused until a later session admits them.
- `parse_trigger_term(term, binders, ghosts) -> Term(binder, root, state, squashed) | None`: `ghosts` None: `loc(block_of(X), b)`;
  else `G(b)` with G a declared ghost that the name parser accepts.
- Callers: `quantifier_problem` (16430, 16434), the antecedent (16520), tie (16563), `wildcard_row_problem` (16673), pf framing (20316),
  `WfContext.hvq` and `lint_ghost_domain_use` (names). The domain rule needs the owner method's formals (it has `decls`).

### 6.2 Rules
- **R1 (H1):** every reader refuses what the parser cannot read: 16524, 16574, 16578, 16582 become refusals; pf framing refuses a binder
  with no root (its `continue` stays only where no read of that binder's term exists, which R2 makes exact).
- **R2 (H2, H3; replaces `computed_loc_problem`'s `loc(`-only walk):** in one quantifier's antecedent and body, every `loc(`, `member(`,
  `parent_of(`, `lvloc(`, `hvq_`, `hva_`, `pf_`, `pg_` term whose text names a binder is (i) a trigger term of this quantifier, or (ii) in
  `f__wf` only, `loc(block_of(X), b)` with X the root of b's ghost. A field read's receiver that names a binder is (i) only, and names that
  binder alone. `block_of(..)`, `offset_of(..)` of such a term are free. Also run on the marked row's reach.
- **R3 (field):** all reads of one trigger term in one quantifier have one element suffix (`v_T`, `d_T`).
- **R4 (H1 reachable hole, 16594):** an index the tie rule cannot read is refused, not skipped.
- **R5 (H6):** the name parser in the declaration rule and in `hvq`; the ghost set a `__wf` method's rows may use is its own parsed names.
- **Binder-free reads (item 11 (2), second half):** the corpus has one shape. Whether the lowering writes others inside a body (a second
  pointer's `*m`, a global scalar, a cell `X.v_T`) I **could not confirm** (no probe in my briefing). Proposal: no new rule for them until
  il-analyst-L lists the shapes; then admit those by name.
- Not in this list: `D && false` (below). Nothing in `lint_quantified_rows` or `witness_entries`.

### 6.3 Twins (each one change of a clean corpus-shaped fixture, must be refused)
read over another root; read at `member(x, 0)`; `member(x, q0)` receiver; `member(x, (q0 + 1))`; leaf receiver over the trigger term
(admitted later, refused today); `loc(GB_g(), q0)` under a `block_of(x)` trigger; binders crossed; mixed suffix on one term; `f__wf` framing
slot over another root; ghost `_m1`, `_r0`; ghost root no formal; ghost root a non-`Ref` formal; another method's ghost; bare-`q0` index in
an `assert` and in an `invariant`; unit calls of the antecedent, tie, pf-framing readers with an unreadable term (unreachable through the
file path today).
**Positives:** one and two binders; `f__wf` framing row; pointer-element fact (a); unindexed read `a[r]` (`forall_max_index`); `fnptr_ext`
ghost; per-state two sets; alias doubled sets; app-guard line; `GA` named array; temporary root; offset index; negated `ensures`; marked row.

**Lint tests expected to flip:** none found by reading (`UserQuantifierTests`, `WfQuantifierTests`, `PartCTieTests`,
`PartCBinderIndexTests`; the `test_listed_admission_a_tie_over_an_undeclared_ghost_function...` line stays unjudged). **Not run.**

### 6.4 Mutation classes (`lint_mutate.py`)
`fq-read-root`, `fq-read-slot`, `fq-read-member-index`, `fq-read-leaf`, `fq-read-crossed`, `fq-read-field` (generated only where the term
has two reads), `fq-wf-slot-root`, `fq-ghost-suffix`, `fq-ghost-root`, `fq-trigger-root`. Inserted **before `"loop-test-dropped"`**
(`CLASSES[25]` of 482; checked: in no slice), `FQ_CLASSES` by the prefix `fq-`, dispatch in `generate` (5544), scope `contracts`, a count
pin in `test_lint_mutate.py`.

### 6.5 The battery (`S/tools/lint_battery.py`, written; base results `lint-owner/battery-base.md`)
`lint_battery.py [--lint <scripts>] <vpr files or dirs> --out <md>`; sample `lint-owner/battery-files.txt` (21 corpus files, one per form;
0 problems unmutated; about 2 min at 2 jobs). Totals at the base lint:

| mutant | made | refused | pass |
|---|---|---|---|
| trigger root swapped / two roots crossed / ghosts crossed | 43 | 43 | 0 |
| ghost name `_m1` / `_r0` / bogus root (refused by fact (a) only) | 57 | 57 | 0 |
| sets merged / dropped | 12 | 11 | 1 (a per-state set of an `assert`: harmless) |
| facts (a), (c), (d) | 29 | 29 | 0 |
| fact (b): other root, state crossed | 7 | 7 | 0 |
| fact (b): slot shifted by 1 | 10 | 0 | **10** (item 11's stated limit) |
| body read: other root | 33 | 8 | **25** |
| body read: `member(x,0)`, `member(x,q)`, leaf receiver, `GB` slot (each) | 51 | 13 | **38** |
| body read: other field / other binder | 51 / 13 | 23 / 4 | **28 / 9** |
| `f__wf` framing slot over another root | 6 | 1 | **5** |
| `f__wf` row, ghost state swapped | 5 | 3 | **2** |
| `D && false` | 76 | 30 | **46** (every `assert`, `invariant`, wf `assert`) |

The body-read refusals that did happen are incidental (marked-row and fact rules), not a tie of read to trigger.
By their text (not prototyped on these mutants) R2 to R5 close the body-read and framing-slot rows, except another field where a term has one
read (R3 sees two or more). They do not close the shifted tie, the state swap or `D && false`.

### 6.6 For the orchestrator
1. **`D && false` passes and no shape rule can refuse it:** the corpus itself writes `&& false`
   (`forall_invariant_unframed_read`, 2 occurrences). T-L's second outcome calls a clean mutant that changes the proof blocking; the only checks
   on it are the must-fail tests and `viper_mutate.py`. Proposal: list it in record 0082 under "what the lint cannot check", with the wf
   row's state and the shifted tie slot. **Needs your decision.**
2. R2 reads item 11 (2)/H3 as "every address term naming a binder", wider than "every heap read", and needs form (ii) for `f__wf`.
3. Binder-free reads: the shapes from il-analyst-L before a rule (6.2).
4. The leaf source: the third outcome for session 2 (section 4).
