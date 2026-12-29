# The live sessions' functions and the outline of `loop()` (Opus, read-only)

Kept from the planning of M4.8 (2026-12-29); the agent's final report, unedited. Lines are of `6a648313a2`; nothing was built or run.

State read 2026-12-29 23:16Z; both sessions are still moving. Line numbers are BASE's unless marked otherwise.

Prefixes: `W` = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees`, `low` = `W/m4.8/src/vir/lower.cpp`, `S7` = `W/s15/build/s15/s7`, `C3` = `W/cxx-library/build/cxx-library/s3`.

## 1. LIVE 1 (S15 session 7)

**`low`, (i) reached only from `loop()`**

| Function | BASE lines | Edit |
|---|---|---|
| `struct WAtom`, `struct WArr` | 3157-3189, 3193-3212 | `is_const`, `unsaid`, amount fields |
| `written_atoms` | 33801-33995 | marks const leaves, notes roots |
| `written_array_checks` | 34218-34300 | const-share rows, entry amounts |
| `written_array_invariants` | 34303-34358 | amounts, values kept below write |
| new `holds_struct`, `written_array_roots` | after 34393 | liveness of array-only structures |
| `written_notauto_l` | 34395-34415 | excludes array roots |
| `written_splits` | 34419-34462 | splits on array roots |
| `written_amounts` | 34477-34495 | const leaf takes held amount |
| `written_rows` | 34518-34591 | place holds the const share |
| `written_checks` | 34595-34685 | const-share rows, both edges |

**(ii) Others in `low`**

| Function | BASE lines | Edit |
|---|---|---|
| `const_leaf_words` | 1046-1138 | root words on method heads |
| members beside `fq_leaf_roots_` | 17679 | two new maps |
| new `aw_note_leaf_root` | after 18142 | notes the pointer local's type |
| `fq_leaf_witness` | 18418-18437 | saves roots per method |
| `function`, `pure_function`, `wf_method` | 40718, 42860, 43409 | one `clear()` each |

**Self-test:** the include goes in after `src/viper/selftest.cpp:1665`, and the call `define_const_mem_written_cases()` after :2240. `selftest_cases118.inc` is new (365 lines).

**Lint** (uncommitted in `S7/lint-wt`, repaired after a failed audit; newer than `lint-w.diff`)

| File | Changed (BASE lines) | New |
|---|---|---|
| `scripts/lint_viper.py` | `const_root_types` 12455-12479, `_const_required` 12493-12496, `const_word_table` 12499-12546, `_lint_vpr_once` 36284-36643 (4 spots) | after 12481: `const_pointee`; after 12786: `WrittenConst`, `_aw_row`, `lint_written_const`, `_written_const_body`, `_written_const_arrays` |
| `scripts/lint_mutate.py` | class texts 388, class list 584, `cm_mutants` 7660-7801 | after 7655: `cm_aw_elsewhere`, `cm_aw_share_mutants`, `cm_aw_mutants` |
| `scripts/test_lint_viper.py` | none | `ConstWrittenAtomTests`, at 51149 |
| `scripts/test_lint_mutate.py` | `CmClassTests` 3718, 3734 | `CmAwClassTests`, at 3760 (file end) |

**Documents:** `memory.adoc` 2393-2394, record 0078 line 154, `encoding.md` 3573 and 3596, `questions.md`, `m8.md`.

## 2. `loop()`: `low` 34696-37178

**LIVE 1 changes no line of `loop()` itself.** Each helper below has `loop()` as its only caller, except those marked *.

| Part | Helpers (BASE lines) | State |
|---|---|---|
| Reach of writes | `writes_in`* 32452-32550 | free |
| Cell places | `loop_places` 32908-33761 | free |
| Keys | `key_root_ref`* 32663-32694, `held_keys`* 32816-32876 | free |
| Array places | inline from 34968; `ap_slot`* 31587, `ap_perm` 31601, `ap_quant` 31636 | free |
| Range places | `range_places` 32089-32258, `rp_quant` 31757, `range_marked_rows` 31867 | free |
| Least share | `loop_keeps_first`* 31921, `loop_range_least` 31980, `loop_harr_least` 32060 | free |
| Heap array parts | inline from 35293; `heap_arr_range_hit` 37307, `heap_arr_lo`/`hi`* 37290-37299 | free |
| Written atoms, build | `written_atoms` 33801 | **edited** |
| Written atoms, resolve | `resolve_written` 33999, `resolve_written_arrays` 34105 | free |
| Written arrays | `warr_quant`* 34149, `written_array_splits` 34154 | free |
| Written arrays, rows | `written_array_checks` 34218, `written_array_invariants` 34303 | **edited** |
| Written guards | `written_notauto_v`* 34370 | free, but new code lands at its end |
| Written guards | `written_notauto_l`* 34395, `written_splits` 34419 | **edited** |
| Written values | `written_values` 34498 | free |
| Written amounts, rows | `written_amounts` 34477, `written_rows` 34518, `written_checks` 34595 | **edited** |
| Owners | `owner_loop_sites` 37807, `loop_owners` 39346, `owner_values` 39295 | free |
| Owner rows | `owner_invariants` 39486, `owner_rows` 39697, `owner_pair_rows` 39806, `owner_flag_rows` 39885 | free |
| Block sites | `resolve_blocks` 38443, `wblock_invariants` 38837, `wblock_rows` 38980, `wblock_splits` 39177 | free |
| Held owners | `loop_global_owners`* 5325, `loop_leaf_owners`* 5348, `loop_cell_owners`* 5684 | free |
| Flags, ghosts | `flags_kept_entry` 5557, `flags_kept_row` 5644, `framed_owner_ghosts` 5870 | free |
| Predicate loops | `loop_cell_rows` 41686, `loop_unit_rows`* 41730 | free |
| Wand rows | `kept_edge_rows` 27933 | free |
| Leak row | `loop_may_allocate` 38362, `loop_token_exemption` 38388, `predicate_leak_rows`* 30518 | free |
| Inline: entry rows and conjuncts | 36041-36320 | free |
| Inline: written-atom calls | 36323-36349 | free text, callees edited |
| Inline: user invariants | 36475-36735 | free |
| Inline: back edge | 36913-37140 | free |

## 3. LIVE 2 (C++ library, session 3)

It touches **none** of: `src/vir/lower.cpp`, `src/vir/check.cpp`, `src/viper/*`, `src/driver/report.cpp`, `lint_viper.py`, `viper_mutate.py`, `mutate.py`, `run_tests.py`, `memory.adoc`, `error-messages.adoc`. It has nothing under `include/`.

Its worktree diff understates it: about 1,200 lines of `encode.cpp` wait in the snapshot `C3/j3-wt` (b0e6ad45a8), still under repair.

| File | Committed (72c47ad6dc) | Pending |
|---|---|---|
| `src/backend/encode.cpp` | `verify_encode` 66986-67168 | `library_class_in` 23563-23612; `reject_library_size` 23615-23629 (+~500 lines); `bound_form` 29425-29514; before `cxx_library_directories`; `search_constant` 31242; `unjudged_type_in_later_contract` 31599-31674; after `braced_template` 63595 (+544); `run` 66202 |
| `src/backend/verify_config.h` | yes | yes |
| other `src/backend` | `annotation_checks`, `config_macros` (+`_measured.inc`), `macro_channel`, `pp_scan` | none |
| `src/driver/verify_main.cpp` | `verify_command` 766-1211 | same function |
| `src/driver/two_readings.cpp` | after 1662; `check_empty_braces` after 4257 | about +800 after 1391; +83 more |
| `src/driver/pipeline.cpp` | `run_pipeline`, after 30 | none |
| `src/driver/selftest.cpp` | `test_pipeline` 1342, `test_config_macros` 1551, two new tests, `run_selftest` 4919 | +285 after `test_empty_braces` 4278 |
| `scripts/check.sh` | lint stage, after 140 | header 5-8; "edg configuration", after 166 |
| `scripts/run_selftests.py` | none | `SUITES`, after 70 |
| other scripts | `config_macros_table.py`, `stdlib_macros.py` and its test, `test_check_parts.py` | `stdlib_values.py`, `.txt` and its test, `test_check_parts.py` |
| `doc/` | `verifying.adoc` | `verifying.adoc`, `annotations.adoc` 280-284, `library_size.cpp` |

BASE's own `encode.cpp` differs from main (S15 session 6), but in none of these functions.

## 4. Shared append points

| Point | BASE | s15 | cxx-library |
|---|---|---|---|
| Last `selftest_cases<N>.inc` | 117 | **118** (in the list after 114) | 116 |
| `VIR_CASES_MIN` / `VIR_REJECTIONS_MIN` | 6201 / 2005 (`check.sh`:253-254) | same, though 34 `.vpr` files are new | same (:257-258) |
| `test_lint_viper.py` | 52,065 lines | +144 at 51149, not at the end | 51,806 (main's) |
| `test_lint_mutate.py` | 3,764 lines | +22 **at the end** | 3,713 (main's) |
| `questions.md` | ends with 1562 | +1563 (range 1563-1599) | untouched; 2158-2162 drafted in `C3/orch/questions-s3.md` |
| `m8.md` | last section :1276 | new section inserted **before** it | untouched; notes drafted in `C3/orch/notes-cxxlib.md` |
| Last decision record | 0084 | 0084 | 0084 |

The next free self-test number across all trees is **119**.

## 5. Session 7's progress (`S7/orchestrator-state.md`)

- **Commits:** none cut yet; HEAD is still 6a648313a2.
- **Commit 11 (Part W):** proof 1 is green and Audit W passed with three should-fix items. It waits for the test-mutator's hand-back, then counsel.
- **Left:** 11L (the lint: audit failed, repaired at 23:15Z, re-read and suites running), then Commit 12, the row's close.

### Critical Files for Implementation
- /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/src/vir/lower.cpp
- /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/src/viper/selftest.cpp
- /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/scripts/lint_viper.py
- /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/src/backend/encode.cpp
- /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/scripts/check.sh
