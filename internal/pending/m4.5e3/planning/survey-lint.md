# Lint survey for M4.5e3, read on main `c29229d6fd`, 2026-12-26

I ran nothing: no lint, test or build. "Refused" and "clean" below come from reading the code. `L` = `scripts/lint_viper.py`, `T` = `scripts/test_lint_viper.py`, `M` = `scripts/lint_mutate.py`, `TM` = `scripts/test_lint_mutate.py`.

## 0. Main findings

1. **All new text is refused today**, at one test: the trigger regex at `L` 16423. Default deny holds.
2. **Widening 16423 alone turns four other rules off without a message.** Each re-parses the trigger with its own copy of the regex and returns "no problem" when it cannot read it (section 3, H1).
3. **The body of a user quantifier is never compared with its trigger.** A read of another root, leaf or field than the class's is clean once the shape passes. This is an old weakness that member paths make much worse (H2).
4. **Traps 1 and 3 are fail-closed today only by accident.** The rule that collects atoms (`method_atoms`, `L` 16934) does not see structure-leaf rows at all, so every fact about a structure formal's ghost is refused. If it is widened with (formal, field) only, trap 1 opens.
5. **For F1's central case, the file often has no layout table.** `p[i].x` over a structure without an array member, reached only through a pointer, has a witness entry but no `alloc_struct_…` method.
6. **No live branch has a committed change to the lint files.** I diffed `m4.5e1f`, `m5b` and `s18` against their merge bases with main. `m4.5e1f`'s plan (its line 115) will edit `lint_quantified_rows`, `_string_call_problem`, `lint_offset_calls` and `array_copy_call_problem`, and add `lint_least`. M4.5e3's functions are disjoint from these.

## 1. The rule table

**Common base.** `IDENT` (3225) is `[A-Za-z_$][\w$']*`. `classify_quantified_lines` (17658-17743) owns every `requires|ensures|invariant|assert|exhale` line of a method or `pf_` function that holds `forall q<n>`. `lint_quantified_rows` (18860) takes its verdict at 19036-19046.

| Rule (lines) | Text it admits | New text today |
|---|---|---|
| `quantifier_problem` (16397-16465), trigger at 16423 | `loc\(\s*block_of\(\s*(IDENT)\s*\)\s*,\s*(IDENT)\s*\)`; one trigger set, one term per binder | (i), (iii), (iv): refused |
| same, body | no `forall`, `acc`, `perm`, `forperm`, `inhale`, `assume` (16338); one `(D) ==> E` (16481); type range present (16614); no computed `loc` (16633) | (ii): **admitted**, one or two steps |
| `quantifier_antecedent_problem` (16501-16540); only `requires`/`ensures` and the negated clause (16768, 16851) | index exactly `(q0-offset_of(X0))`, optionally `+/- c` (16521); each tie `(qj == (offset_of(Xj)+E)[+K])` (16530) | F1: fits, because the index is relative to the root pointer. F2/F3 contract: refused, a block term has no `offset_of(X)` |
| `quantifier_tie_problem` (16543-16611) | same trigger regex (16556); index regex 16576; in `f__wf` the root matches by `endswith("__X_pre"/"_post")` (16564) | wf ghost with a path: refused ("not the root of the trigger term") |
| `wildcard_row_problem` (16657-16679) | trigger regex 16666; `acc(loc(block_of(X), q).f, wildcard)` | (iii): refused. `_range_acc` (16144) already takes a leaf `cell`, so this is a small change |
| `marked_row_shape` (16157), `user_wildcard_row` (17746) | the same rule, for the map's expected reason (19352) | follows from the row above |
| `loop_prior_verdict` (16700-16742), `loop_clause_scopes` (17485) | each prior quantifier passes `quantifier_problem` and equals an earlier clause of the same loop | no change of its own needed |
| `_guard_problem` (16682) | one parenthesised guard | no change |
| `wf_assert_verdict` (17266-17323) | triggers `G(q<j>)` with G a declared ghost (16427); heap-free body | (v): any name passes this rule; the tie rule then refuses a path |
| `lint_ghost_domain` (17358), `lint_ghost_domain_use` (17425) | parameters `Int` or `Block`; name must only **start with** `hvq_<method>__` (17458) | (v): **admitted**, whatever follows the prefix |
| `wf_fact_verdict` (17094-17239) | table below | (v), (vi): refused |
| `negated_ensures_problem` (16824), `pf_quantified_clause` (20211), `pf_framing_ok` (20231), `lint_pf_quantified_framing` (20267) | `pf_` functions only; trigger regex 20309; row trigger `hvq_<f>__<x>_pre(q)` (20316) | not reached by F1 (record 0064 item 17: no `pure` function over structures until M4.5f1) |
| `app_guard_quantifier_problem` (17566), `_reads_as_markers` (17551) | a line holding both a user quantifier and a `pf_` application (17723): each quantifier equals the callee's clause at the arguments; reads matched by regex 17562 over `loc(block_of(IDENT), q)` | F2/F3 argument whose callee has a quantified `requires`: refused, unless the printed text equals the plain substitution (**not confirmed**) |
| `hva_fact_problem` (20582-20753), `_callee_quantifier` (20505) | (i) range and (ii) callee's `ensures`: any heap-free argument (20626). (ii) with a quantified callee needs the argument to be a formal with a ghost (20520). (iii) keep fact needs an `IDENT` argument (20684) | (i) and plain (ii) with `loc(member(p,1),0)`: admitted. Quantified callee and keep fact: refused |

**The four wf facts.** The name is split by `WfContext.hvq` (16918): strip `hvq_<method>__`, then `HVQ_TAIL_RE` `^(?P<p>.+)_(?P<state>pre|post)$`. A path therefore becomes part of `p`.

| Fact | Lines | Why a path, global or member root is refused today |
|---|---|---|
| (a) type range | 17182-17195 | `fields_of(p)` must have exactly one field (17193); it is empty for `p_p__0_m1` |
| (b) scalar tie | 17126-17150 | `atoms_of(p)` is empty (17132) |
| (d) ground form | 17109-17125 | the slot must be `offset_of(<p with path>)` |
| (d) range form | 17203-17228 | same, plus an atom with that formal name |
| (c) one block | 17230-17238 | the guard must be `block_of(x)==block_of(y)` with x, y the full tails (17232) |

**Two parsing traps in contracts.**
- `method_atoms`' "read" regex (16946) needs `[^()]*` between the comma and `).v_`, so it never matches a member read.
- `parse_range_quantifier_full` and `parse_leaf_row` accept `q0<=N` as an upper bound, because `<(?P<hi>.+)` also matches `<=` (14535, 14574). A bare `q0` index over a variable block could be read as a range row. `parse_block_row` needs digits and is safe.

## 2. How the lint knows a structure's layout

**What exists**
- Witness: `witness_entries` (21166), `witness_global_types` (21172), `witness_type_of(…, method, root)` (21232). The root must be a formal or result of that head, or a `GB_` global. Head lines of `pf_` functions carry none (21212).
- Tables per type: `_tables_of_type` (21127), whose only caller is at 2873. `_SCALAR_ARRAY_FIELDS` (14708) maps a member key to the field of a scalar member array, which serves F2.
- `_GB_ARRAY_FIELDS` (15820, filled by 15823ff) gives a global scalar array's field, `None` for arrays of structures. It serves F3 over scalars.
- `bound_locals` (15904) gives the **counts** of a bound local, not its field. Its resolver `witnessed_type` (15936ff) follows a local that copies a formal, but it is a nested function.
- `parse_leaf_row` (14547), `parse_struct_chain` (1126) and `parse_block_leaf_row` (2247) read leaf receivers for binder-`k` rows and are reusable.

| Root | Can `member(…, j)` be resolved to a leaf and field today? |
|---|---|
| Structure formal | Type yes; field **no** |
| Local array of structures | Only with an array leaf: `agg_row_allocs` drops the others (13414). `aggregate_array_problem` (11547) does return the leaves |
| Member array of scalars | Yes, through `_SCALAR_ARRAY_FIELDS` under the witnessed type |
| Global scalar array | Yes |
| Global array of structures | Only with an array member of scalars: `sarr_global_leaves` (14191) |

**What is missing**
- A table type → {leaf path: field}. `struct_allocation_problem` builds it as the local `leaves` (from 1330) and exports only the array parts through `shape_out` (1381, 1383).
- That table's source in the file. `lower.cpp` 992-1000 emits `alloc_struct_…` unconditionally only for structures **with an array member**; others need an allocation site. The alternative source is the method's own leaf rows (`acc(loc(member(loc(block_of(p),k),j),0).v_t, amt)`), which an alias with no atom of its own lacks.
- Per-term type lookup. A two-table unit is judged per (method, first receiver on the line) (`_receiver_of_line` 21402, `authoritative` 27180ff). A clause over `S* p` and `T* q` is thus judged under `p`'s type alone. `lint_contract_length_counts` (20945) shows the per-term pattern to copy.

## 3. Default deny, and where new text could pass unseen

The rules are positive identification for the line kind, the trigger, the shape of `D ==> E`, the exact `D` in contracts, and the wf facts. They are a **list of bad forms** for the consequent `E` and for the extra antecedent `path`. Each hole below needs a rule in the plan.

- **H1, fail-open re-parsers after widening.**
  - 16516-16517: `return None` when a binder has no parsed root. The antecedent pin is off.
  - 16566-16567: the same for the tie rule.
  - 16586-16587: index not of the known form, "not judged". A block-term index in an `assert`, `invariant` or wf row would pass.
  - 20313-20315: `x is None … continue`. The framing-presence rule is off for that class.
  - Remedy to plan: one shared trigger parser, and refusal where it fails.
- **H2, reads not tied to triggers.** Nothing requires each `loc(…q<j>…)` read in `E` to be its binder's trigger term, nor its field to be the leaf's. `p[i].y` in place of `p[i].x` would be clean.
- **H3, `computed_loc_problem` looks only at the second argument of `loc(`** (16638-16645). `member(X, q0)` and `member(X, q0 + 1)` pass, as does `block_of(parent_of(block_of(L)))`.
- **H4, framing, bound and flag rows are not identified.** An `assert` with `E` = `true`, another leaf's framing or another block's bound passes `quantifier_problem`.
- **H5, no presence rule.** A deleted framing, bound or flag row is clean, except for `pf_` functions (20267). Record 0067 leaves presence to `viper_mutate.py`.
- **H6, ghost names.** The declaration rule checks the prefix only (17458). A root that is no formal or global, or a path the type lacks, passes there.
- **H7, a wf row's ghosts are not tied to the clause they stand for.** A row over leaf x's ghost where the clause reads leaf y, or `_pre` for `_post`, is clean.
- **H8, fact (b).** The lint never ties `hv_e<k>_<st>` to the place read (record 0061 item 11 lists it). `WF_METHOD_GHOST_RE` (10142) allows `_m<k>` steps in the name, so a path comparison is possible.
- **H9, fact (d) per leaf.** The atom is matched on `x.formal == p` alone (17219-17223). Once atoms carry leaves, an atom on `.x` would justify keeping `.y`.

## 4. The old traps, lint side

- **Trap 1 (one ghost shared by two leaves): still true as a risk, currently masked.** A leaf-blind `hvq_m__p_p__0_pre` is refused by fact (a), because `method_atoms` reads only `loc(block_of(X), k)` rows (16949-16959) and `acc(IDENT.v_…)` cells (16961). If leaf rows are added with field only, two `int` leaves give the single field `{v_int}` and 17193 passes the shared ghost.
- **Trap 3 (fact (c) compares fields only): still true.** Now at 17235-17237. It would admit `.x` of `p` equated with `.y` of `q`. The guard comparison at 17232 masks it today. Type and path must be added, and the guard's forms for `GB_g()` and `member(…)` blocks.
- **Trap 7 (computed `loc(…parent_of…)`): still true.** The kept text has `loc(member(loc(block_of(v), offset_of(parent_of(block_of(L)))), 0), 0)` (`scripts/testdata/part_e/real_sarr_loop_reads.vpr:88`). With `q0` inside `L`, the inner `loc`'s index names the binder and 16644 refuses it. The conjuncts without that rebuilt `loc` would pass (H3).

## 5. The mutation tooling

**Organisation of `lint_mutate.py`.**
- `CLASSES` (`M` 384-516) is one tuple. Most families are `CLASSES[index(a):index(b)]` slices.
- From `"kept-step-guard-dropped"` (389) to the end, every position falls inside some slice.
- `LEND_CLASSES` is an open slice to the end. A class appended there joins it and breaks the pin at `TM` 1784.
- `RO_CAST_CLASSES` uses a name prefix and is position-independent.

**Safe insertion.** Put new names before line 389 (for example beside `"loop-test-dropped"`, 388), define the family by prefix, and add its dispatch in `generate` (5035ff). `m4.5e1f` follows the same rule (its plan's line 116), so a merge conflict there is textual: keep both.

**Existing classes for this area** (all `--scope contracts`):
- `tie-true`, `tie-root-swapped`, `tie-first-offset-dropped`, `tie-index-constant-dropped` (`M` 1023ff). They act only on lines holding the literal `forall q0: Int, q1: Int`.
- `scalar-tie-*`, four classes (1131-1161), fact (b) only. The regex needs an explicit ` + ` or ` - `, so `offset_of(p)` alone gets no mutant.
- The generic `row-dropped`, `row-doubled` and `clause-regrouped` also reach `__wf` clauses, not `assert` rows.
- **None** for facts (a), (c), (d), for ghost names, triggers, body reads, marked rows, or `hva_` facts (i) to (iii) of `pf_` callees.

**What "the battery over `f__wf`'s facts" would hold:**
- (a): another type's range; the range over another leaf's ghost.
- (b): state swapped; ghost of another leaf.
- (c): guard dropped; other roots; two paths; two fields.
- (d): guard dropped or partial; count or offset changed; another leaf's atom; post and pre swapped.
- Names: path dropped (trap 1), path of another leaf, root swapped with a global.
- Rows: ghost swapped in a framing row, in its trigger and in its prior.
- Heap side: read leaf ≠ trigger leaf; field changed; framing by another leaf; bound against another block; `D && false`.

**`viper_mutate.py`** has no quantifier-specific class. `assert-dropped`, `conjunct-dropped`, `bound-widened` and `guard-true` (lines 123-124) act on quantified rows. It is the only check on H5. `check.sh` runs neither mutation tool, only their self-tests.

## 6. The lint's tests

| Class (`T`) | Covers |
|---|---|
| `UserQuantifierTests` 8816 (15 tests) | triggers, binders, priors, marked row |
| `GhostDomainTests` 9112 (5) | domain and names |
| `WfQuantifierTests` 9182 (14) | the four facts and the rows |
| `ApplicationGhostTests` 9854, `KeepFactTests` 10018, `KeepFactCellTests` 10810 | `hva_` facts |
| `QuantifiedGuardTests` 10331, `SiteGuardQuantifierTests` 10595, `InvariantGuardQuantifierTests` 10680 | quantified callees |
| `PartCScalarTieBelowTests` 21008, `PartCTieTests` 21106, `PartCBinderIndexTests` 21309, `PartCSecondPointerTests` 21440, `PartCKeepFactOffsetTests` 21519 | record 0065 forms |
| `NegatedQuantifierTests` 33192, `QuantifierReReadTests` 33372, `QuantifierReRead2Tests` 33720, `QuantifierReRead3Tests` 33920 | exact shape and `D` |
| `WitnessTests` 19221 | the witness |

- The first six classes build text inline. Real fixtures are in `scripts/testdata/part_c` (`fq_two_bases`, `fq_neighbours`, `fq_keep_fact`, `e2c4_check_array`), `part_q` and `q76_elems` (`forall_fill_loop`, `forall_check`).
- **No fixture has a member step under a `forall q0`**: grep over `scripts/testdata/**/*.vpr` finds 0.
- I found no existing refusal in `UserQuantifierTests` or `WfQuantifierTests` that names the new forms, so I expect no lint-test flips there. Not confirmed by a run.

**Count pins:**
- No pin on the number of lint rules or of `CLASSES`. `TM` 1783 checks uniqueness only.
- `TM` 824 pins `TIE_CLASSES` = 4 and 887 pins the scalar-tie family = 4. A class added inside those families moves them; other families have similar pins.
- `TM` 249 runs every class against a strict stand-in lint, so a new class is included automatically.
- Token table: `scripts/test_viper_tokens.py` 607 (46 keywords, 33 symbols).

## 7. The token table

Nothing is missing. `scripts/viper_tokens/allowed.txt` lists keywords and symbols only, and this row adds none. `member`, `GB_…` and `hvq_…` are identifiers, checked by shape alone (`[A-Za-z_][A-Za-z0-9_]*`, `token_check.py` rule (d)). A path in a ghost name must therefore use letters, digits and `_`.

## 8. Size

The old table (`m4-5e1e2f-arrays-of-structures.md`, section 1) gives F "quantifiers and applications" **500-900 lint lines**, against 1,550-2,600 in `src/`.

My estimate, without tests:

| Part | Lint lines |
|---|---|
| F1: shared trigger parser, leaf atoms, ghosts with a path, facts (a) to (d) per leaf, marked row, type → leaf table | 400-650 |
| F2: block-term trigger and index in contracts, ghosts of a member place, application arguments | 120-250 |
| F3: `GB_g()` trigger, field and count, ghosts of a global | 80-180 |
| New tie rules for H2, H3, H6, H7 | 120-250 |
| **Total** | **720-1,330** |

Beside it: 250-450 lines of mutation classes, and by the usual ratio 1,000-2,000 of tests.

- **Larger than in December**, because the antecedent pin, the tie rule and the `pf_` framing rule came later. Each holds its own copy of the trigger grammar.
- **Calibration, lint insertions per commit:** ranges over structures 280 (`d3d86d01aa`); pointer arithmetic in annotations 735 (`75d090af7c`); the negated quantifier 392 (`e49cf210d1`).
- **F2 and F3 in code are nearly free:** a bound local `t` already satisfies `loc(block_of(t), q0)`.

## 9. Existing weaknesses this row would lean on

1. `D && path` in `assert` and `invariant` rows is not pinned (comment at 16766-16767; 16463 for wf rows). `(D && false) ==> …` is clean.
2. The prior of a wf row is trusted text: `assert false ==> …` passes (`internal/notes/s9.md` 117-123).
3. An arbitrary `requires` of an ordinary `f__wf` with no binder and no ghost, such as `requires false`, lints clean (`s9.md` 142-144).
4. No definedness row of a `__wf` method is required (`s9.md` 367-368).
5. `_reads_as_markers` and `_callee_quantifier` discard the field of a read (17559-17563, 20531-20533), so a wrong field in a callee's clause is not seen.
6. A second pointer's read inside any site atom's interval is accepted (`T` 21512).
7. A tie's own constant, and an index changed the same way everywhere, are unreadable (`T` 21225, 21235). Both carry over to every leaf class.

## Not confirmed

- The exact text the encoder will print for a member array under a contract binder: `loc(member(p,1), q0)` or `loc(block_of(loc(member(p,1),0)), q0)`. `block_of` in `lower.cpp` 4022-4031 folds only array globals. The index spelling is open too. Both decide F2's lint size.
- Whether `lint_cell_place_chains` (18587) and the held-group and read-only views stay silent on leaf reads under a binder.
- Any uncommitted lint work in the live worktrees, which I did not open.
