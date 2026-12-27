**Survey for M4.5e3, taken 2026-12-26 about 18:10 New York.** I changed nothing: no plan file, no build, no test, no `cd`.

Line numbers are `main`'s (c29229d6fd) unless said otherwise. `src/`, `include/` and `scripts/` are identical on `main` and on `6be6ba957d`, the base of s15 and m5b.

## 0. Branch state

| Branch | Commits beyond `main` | Uncommitted now |
|---|---|---|
| s15 (session 2) | `ec9d6b4a2c`, `410962cb20`, `9e83b3fe0d` (pin move), `9604346b7e` (Part G1) | The worktree is clean. Part G2 exists only as detached snapshot commits; the latest is `fb360787da` (18:00, child of `9604346b7e`). The tables below use it. |
| m5b (pin move) | `ec9d6b4a2c`, `410962cb20`, `9e83b3fe0d`, `5408be799f` | Large: Commit 3 (`encode.cpp` +1257, driver, `annotation_checks`, tests). Commit 4 (vlibc) follows. |
| m4.5e1f (session 1) | `375572fb66` (plan), `57ece29be0` (merge of `main`) | Only decision records 0060, 0061, 0063, 0064, 0065, 0067. No `src` or `scripts` yet. |
| s18 (planned) | `6e9f230c19` (plan; old base `813b96edfc`) | none |

s15's state log: a **joint full check of s15 and m5b** is planned once m5b's Commits 3 and 4 land (about 19:30 to 20:00 tonight), then the merge into `main`. When that happens is not confirmed.

## 1. What each branch changes in M4.5e3's files

### s15 (through `fb360787da`)

**Direct collisions**

| File | Function (`main` range) | Hunks at `main` lines | Effect |
|---|---|---|---|
| `encode.cpp` | `contract_element_address` (1967-2159) | 2003 (+1) | `base = ro_element_base(base);` |
| `lower.cpp` | `contract_read` (16430-16926) | 16757, 16777 (+30), 16778 (+14), 16852, 16858; G1 alone is +13 at 16779 | Reads of read-only blocks are framed by the group. `ro_read` changes from a pointer to a `std::string`. |
| `lower.cpp` | `wf_method` (39313-40220) | 39743 (+15), 39871 (+15), 39875 (+11) | Read-only-block facts. No quantifier logic. |
| `lint_mutate.py` | `CLASSES` (384-525) | 434 (+8), inside the `ro_*` family | `RO_CLASSES` (534) is split into more slices. |

**Within 40 lines of an M4.5e3 function**
- `lower.cpp` `inv_deref` (7312-7336): 7313 (+29). It ends 5 lines before `array_place_hit` (7341).
- No other s15 hunk in `encode.cpp`, `check.cpp`, `lower.cpp` or `lint_viper.py` is that close.

**Other s15 functions in these files (not in your list)**
- **`encode.cpp`:**
  - File top and new blocks: 32-168, 559-580, `global_vtype`, 3675 (+225), 5596 (+82), 21984 (+68), 23728, 24833, 42918.
  - Element and address: `element_base`, `pointer_offset`, `member_array_decay`, `subscript_read`, `array_element_value`, `ro_block_of_address`, `register_ro_address`, `ro_local_value_ok`, `ro_address_site_ok`, `place_address`, `member_read`, `address_of`, `indirect_read`, `address_target`.
  - Contracts and specs: `contract_names_no_read_only`, `contract_variable`, `contract_constant`, `read_array_name`, `contract_expr`, `expr_node`, `comparison`, `old_call`, `old_c`, `spec_atom`, `spec_scan_*`.
  - Globals, statics, initializers, driver: `check_attributes`, `global_read`, `encode_named_variable`, `read_global_init`, `read_struct_global_init`, `resolve_global_inits`, `spread_unknown_globals`, `static_local_decl`, `refuse_handed_out_static`, `mention_*`, `folded_null_text`, `fn_source`, `is_fn_untyped`, `call` (31562-31762), `initializer`, `init_cell_value`, `init_element_value`, `verify_encode`.
- **`check.cpp`:** `ro_k1`, `ro_owns_param`, `ro_walk`, `ro_stmt`, and new code at 12958-13069.
- **`lower.cpp`:** `program_start_method`, `inv_elem`, `global_ref`, `read_only_group_rows`, `held_groups`, `own_live_perm`, `held_group_call_rows`, `call_atoms` (19828-19856, 20427-20580), `result_splits`, `literal_returns`, `held_keys`, `loop` (32034-32039, 32756 +18), new code at 14611-14706 and 25314.
- **`lint_viper.py`:**
  - `_lint_globals_rows`, `lint_contract_length_counts`, `lint_witness_needs`, new code at 21324 and 25427.
  - The `ro_*` family (23882-24715, including `lint_read_only` and `ro_body`).
  - `HELD_CELL_ROW_RE`, `SNAPSHOT_BASE_RE`, `lint_held_snapshots`, `_held_lend_context_ok`, `_held_lend_rows`, `_lint_vpr_once` (27513).
- **`lint_mutate.py`:** new code at 293 and 1774 (+437), `ro_mutants`, `generate`.
- **Tests and other:** `test_lint_viper.py` and `test_lint_mutate.py` (appends at the end, plus in-place edits in G2), new `selftest_cases106.inc`, `selftest.cpp`, `vir.h`, `internal/encoding.md` (append at end), 136+ files under `tests/memory`.

### m5b (committed and uncommitted)
- **Direct collisions: none.** Nothing within 40 lines either.
- **It does not touch** `src/vir`, `src/viper` or the lint. Its plan makes such a change a stop.
- **`encode.cpp` functions:**
  - File top (32-213), 6575, 22444, 22832 (+435), 50663 (+636), 52968.
  - `collect_array_elems`, `collect_matrix_elems`, `lone_zero_chain`, `check_attributes`, `split_guard`.
  - `constant`, `constant_value`, `names_seq_class` (+56 after it), `reject_computed_sizeof_operand`, `static_assertion_condition`, `local_const_use`, `encode_named_variable`, `address_constant`.
  - `read_global_init`, `read_struct_global_init`, `read_array_element`, `encode_named_enumerator`, `fn_source`, `is_fn_untyped`, `is_null_pointer_node`, `heap_is_null`.
  - The initializer and slot collectors (42860-44178), `return_statement`, `switch_statement`, `statement_by_kind`, `constant_int128`, `detect_int_in_truth`, `Encoder::run`, `verify_encode`.
- **Other:** `annotation_checks`, `register_attributes`, `verify_config.h`, the driver, `test_run_tests.py`.
- **Merge note from s15's state log:** every constant the encoder reads must now go through `Encoder::kept_constant(a_constant_ptr, const a_source_position&)` before `constant_text`, and `decimal_value` becomes a non-static member. New constant reads in M4.5e3 would need this after the merge.

### m4.5e1f
No source changes yet. See section 2.

## 2. What is still to come, per plan

**M4.5e1f** (its section 1)
- **Session 1, `lower.cpp`:** "`call_atoms` rows "1." (20084 to 20145), "4." (20496 to 20645), "4b." (20652 to 20808); `array_copy_stmt` (8362 to 8404); new functions … in a block of their own; two counters". None of these is in your list.
- **Session 1, lint (one direct collision):** "new `lint_least` and its call; the amount grammar; **`lint_quantified_rows`**, `_string_call_problem`, `lint_offset_calls`, `array_copy_call_problem`".
  - The plan also lists refusals of the new line at RO4 (24570), the dispatcher's statement list (28199) and the kept-walk step (26209).
- **Session 1, other:**
  - `lint_mutate.py`: "new classes **outside every family slice**".
  - `lowered.h` and `emit.cpp`: one statement kind.
  - `internal/encoding.md` 1222-1238 and `memory.adoc` 1055-1060.
- **Session 2** (after S15's close is in `main`): "the heap array parts, S15's shares of read-only blocks at calls, copies and loops, the `ro_*` rules".
  - It names `loop()` (32130-32133) and `range_row_amount` (28097-28143). The latter starts 5 lines after `range_place_hit` (28085-28092).
- **Rule:** "No new code within 40 lines of a hunk of `git diff main s15`", with a trial `git merge-tree` against s15 and m5b before each cut.

**S15 sessions 2 to 5** (its sections 1 and 4)
- **Session 2:** "`encode_named_variable`, `address_of`, `static_local_decl`, `global_vtype`, `read_struct_global_init`, the function-pointer gates …, `mention_use`. il-analyst-V: `ro_k1`, `ro_walk`" (mostly visible above).
- **Session 3, Part A:** `const` arrays of other element kinds; record item 7 says "`elem_leaf_perm`, `row_perm`, `mat_perm` take the share".
- **Session 4:** Part S, string atom on a result; Part P, read-only address as initializer.
- **Session 5:** Part M, `const` members. M4.5e1f's table adds "perhaps `array_copy_stmt` (Part M) and `call_atoms`' string block", and later `lint_freezes` and `lint_string_atoms`.
- **Quantifiers:** its "Not built" list keeps "a read-only block where record 0075 items 9 and 11 refuse one (`old`, a quantifier, …)". No session names a quantifier function.

**Pin move, remaining**
- "**Commit 3: Part T.** … 1042's refusal" (being written now, and wider than planned: question 1614).
- "**Commit 4: Part L.** … `third_party/vlibc`".
- Then the records. "**No file under `src/vir`, `src/viper` or the lint changes**".

**S18**
- "`encode.cpp` | H1: one call at the last gates (about 52855); H2: `contract_type`, `contract_expr`, `walk_contract_attribute`, `reject_private_names`, `reject_private_names_in_counts` (10921 to 11810 …); U: `NodeAccess`, `note_chain`, `note_place…`".
- "`check.cpp` | U: `stmt()`, the `Unfold` case (8737 to 8790)".
- "`lower.cpp` | U: `inserted_unfold`, `guarded_unfold` (11607 to 11660)".
- "lint | U: `chain_unfold_head`, `chain_unfold_problem`, `lint_list_blocks`; one new mutant class".
- Page: `memory.adoc` 3104-3109. No collision with your list.

**MA A1** (starts after M4.8)
- `encode.cpp`: only "`Encoder::call`: one branch" and "one `#include`".
- "`lower.cpp`, `check.cpp`, `emit.cpp`, `scripts/lint_viper.py` … **nothing**".
- Shared with you: `selftest.cpp` ("one include and one registration of `selftest_builtins.inc`") and the two floors in `check.sh`.

**MA A2** (after A1)
- `encode.cpp`: `statement_by_kind`'s `stmk_asm` case, one include, the function count, possibly `encode_contract`.
- "`src/vir/*`, `src/viper/*`, `scripts/lint_viper.py` … **nothing**".

**M4.8:** a grep of `internal/notes/m4.8.md` for your function names found nothing that names them. It mentions quantifier forms and limits only.

## 3. Shared append points

**Self-test case files**
- Highest on `main`: `selftest_cases105.inc`. s15: `106`. m5b and m4.5e1f: `105`. s18: `104`.
- M4.5e1f takes `108`: "107 is left to S15". **Confirmed**; no s15 tree or briefing has a 107 yet.
- **Use `109` for M4.5e3.** S18 "takes the next free `selftest_cases<n>.inc` at its start", so re-check then.

**`selftest.cpp`:** a new file adds two lines.
- `#include "selftest_cases109.inc"` after line 1657 (`105`).
- `define_<name>_cases();` after `define_cof_cases();` at 2219.
- s15 adds at both places (`106`, `define_cstl_cases();`, `define_rosg1_cases();`), so a conflict there is certain and trivial.

**Count floors**
- `scripts/check.sh` 210-211: `VIR_CASES_MIN=5497`, `VIR_REJECTIONS_MIN=1717` on `main`, s15, m5b and m4.5e1f. **No branch has moved them**; the merge sets the sum.
- s15's G2 state reports 5615 cases and 1792 rejections.
- `test_run_tests.py`: the floors `VIR_CASES_FLOOR = 2448` and `VIR_REJECTIONS_FLOOR = 1571` are unchanged. The branches changed lists only: test class names (9279), the system-fixture header names (20075; m5b uncommitted adds `sysfix_mode_query.h`), `SELFTEST_ONLY_TAGS`, `ChecksSelftestTests`.

**`lint_mutate.py` `CLASSES`**
- Family sets are slices between class names; `LEND_CLASSES` is open-ended to the end of the tuple.
- s15 inserts its classes **inside** the order, in the `ro_*` family before `freeze-dropped`, and adds new slice names.
- A class appended at the very end would fall into `LEND_CLASSES`. M4.5e1f's rule is "outside every family slice", so follow how it places them and give the new row its own slice.

**Decision records**
- `main` has up to 0078; no branch files a higher one.
- Reserved: 0079 (MA A1), 0080 (MA A2), 0081 (M4.5e1f).
- **Free: 0082.**

**Question numbers**
- Held: S15 1526-1599; pin move 1600-1649; CI side 1700-1729; S18 sessions 1730-1749; MA 1800-1899; M4.5e1f 1900-1949.
- **Free: 1950-1999.** I found no reservation of it in `internal/` or `.claude/` on `main`, s15, m5b, m4.5e1f or s18.

## 4. Documents, and where to place additions

| File | Live edits | Where to add |
|---|---|---|
| `internal/handoff.md` (240 lines on `main`; budget 250) | m4.5e1f adds 2 lines after 63 (§3). s15 and m5b: nothing yet; they will at close. | One short paragraph in §3, not adjacent to line 64. |
| `internal/status.md` | m4.5e1f adds an entry at the top (after 23). | Not at the very top: put it before the MA A2 entry (about line 62). |
| `internal/questions.md` (4580 lines) | s15 and m5b append at their old end (after the CI side section); m4.5e1f appends at `main`'s end. | Insert before `## The CI side session` (line 4562). |
| `plan.md` | m4.5e1f edits line 226; m5b (uncommitted) lines 215 and 402. s15: none yet. | Avoid those lines. M4.5e3's "Moved to M8" text is at 217, close to m5b's 215 and will need care. |
| `internal/notes/m8.md` | s15 and m5b append at old end (s15 G2: +20). `main` inserted the MA sections before the CI section. | Before `## From the CI side session` (line 1071). M4.5e3's existing M8 text is at lines 132-215. |
| `internal/notes/m4.8.md` | s15 G2 adds 5 lines at old 580, where `main` added the MA A2 section (line 581). | Avoid line 581. |
| `internal/encoding.md` | s15 appends at the end (+70); m4.5e1f will edit 1222-1238. | Next to the quantifier sections, not at the end. |
| Decision records | m4.5e1f is editing **0061** (line 98), **0064** (line 737), 0060, 0063, 0065 and **0067** now. s15 G2 amends 0044, 0075, 0076, 0078. | Likely conflict if M4.5e3 adds pointers in 0061, 0064 or 0067. |

**Pages** (all under `/home/matt/Documents/cerastes/cerastes/doc/modules/ROOT/pages/`)
- **`memory.adoc`:** s15 edits 396, 537, 651-654, 1733-1946, 2049-2103 and 3738. m5b edits 537 and 1927-1950. M4.5e1f will edit 1055-1060; S18 3104-3109.
  - Array sections: "Arrays" 658, "Arrays of structures" 732, "Arrays of arrays" 815, "Ranges in contracts" 1005. The 651-654 hunk sits just above "Arrays".
- **`annotations.adoc`:** s15 and m5b edit 424, 1716-1719, 2107-2204 and 2588; m5b also 2448-2492. The `forall` section starts at 1565 and is untouched.
- **`verifying.adoc`:** s15 edits 1245-1371 and 1851-1979; m5b many places.
- **`tutorial/arrays.adoc`:** no live branch changes it.

## 5. The base question

**What s15 and m5b have in `src/` that `main` lacks**
- `ec9d6b4a2c` (both): records only.
- `410962cb20` (both): no `src/`.
- `9e83b3fe0d` (both): pin move Commit 1 (`src/backend`, `src/driver`; `encode.cpp` +63/-15) and the EDG pin.
- `9604346b7e` (s15): Part G1 (`encode.cpp`, `check.cpp`, `lower.cpp`, `vir.h`, self-test).
- `5408be799f` (m5b): Commit 2 (`annotation_checks.cpp`, `register_attributes.cpp`).
- Not yet on a branch: s15's G2 snapshot and m5b's Commit 3 work.

**Effect on the quantifier and application functions**
- **Unchanged by both branches:** every `forall_*`, `fq_*`, `apply*` and `wf_application_facts`/`wf_keep_facts` function, `application`, and all the lint quantifier functions.
- **Changed only by s15:** `contract_element_address` (1 line), and `contract_read` and `wf_method` (additions for read-only blocks).

**Judgement:** cutting from `main` now and merging later looks safe textually, apart from care in those three functions and the certain conflicts at the append points. If M4.5e3 will rework `contract_read` or `wf_method` heavily, merge `main` as soon as the s15 and m5b joint tree lands, possibly tonight, and before editing them. That merge also brings the new EDG pin, with different front-end behaviour and the `kept_constant` rule. I did not run a trial merge (it writes objects), so conflict-freeness is not confirmed.
