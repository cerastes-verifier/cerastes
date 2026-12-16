# lint-owner-2 report 1 (M4.6 session 2, Part B): the lint proof over the regenerated Viper (record 0075 item 18)

Written 2026-12-16 ~05:00 NYC (04:45Z-06:15Z worked). [R] = read or produced this session (the command or file is named), [I] = inferred.
Every lint ran with `CERASTES_JOBS=1`. One lint at a time. Nothing under `src/`, `include/`, `tests/` touched; nothing committed.

## 0. Outcome

**The proof holds: 0 problems in both trees over the final code, the token-corpus test passes, every battery is green.** Two emitter texts my rules did not
expect (both are plain emitter forms, not defects) became two one-condition rule adjustments with twins. No defect of the emitter found.

| command (all `CERASTES_JOBS=1`, from the worktree) | result [R] |
|---|---|
| `git apply build/m4.6/s2/lint-owner/commit2/allowed-exists.patch` | applied (`scripts/viper_tokens/allowed.txt`: `kw exists`) |
| `python3 scripts/lint_viper.py build/m4.6/s2/b1/vpr` (first run, rules as I received them) | exit 1, **269 problems** in 11029 files (`lint-owner-2/lint-vpr.log`): 134 programs' NEW-P rows (x2 messages) + 1 user check (section 2) |
| `python3 scripts/lint_viper.py build/m4.6/s2/b1/selftest/*.vpr` (after rule change 1) | exit 0, `4474 files clean` (`lint-selftest.log`) |
| `CERASTES_TOKEN_CORPUS=build/m4.6/s2/b1/vpr:build/m4.6/s2/b1/selftest python3 scripts/test_viper_tokens.py AllowListTests.test_the_corpus_of_the_table` | OK, 1 test, 270 s (`corpus.log`): `exists` is used, no token missing |
| **final code**: `lint_viper.py build/m4.6/s2/b1/selftest/*.vpr` | exit 0, `4474 files clean` (`lint-selftest2.log`) |
| **final code**: `lint_viper.py build/m4.6/s2/b1/vpr` | exit 0, **`11029 files clean`** (`lint-vpr2.log`, 20 min) |
| `python3 scripts/test_lint_viper.py` (whole; started after rule change 2, the last two tests added after it started) | `Ran 2327 tests ... OK` (1252 s, `full-test-lint-viper.log`); then `StringAtomTests StringFzTests ExistsConfinementTests`: 47 OK |
| `python3 scripts/test_lint_mutate.py` (whole) | 63 OK (`test-lint-mutate.log`) |
| `python3 scripts/test_viper_tokens.py` (whole, with the entry applied, no corpus variable) | 121 OK, 1 skipped (the corpus test) |

The base tree (`build/m4.6/s2/base/vpr`) was **not re-run**: both changes only accept more (a row end, an assert shape that was refused), so no program the
base lint accepted can be refused now [I; predecessor's clean run: 10738 files, `lint-owner-report-1.md` section 6].

## 1. Rule changes (positive identification kept; each with its twin)

1. **NEW-P, the end of the marked `wildcard` row** (`lint_viper.py`, in `lint_string_atoms`, "the permission rows of the `str_fz_<cell>` applications").
   Emitter text (`str_call_array.c.c23.vpr`): the binding is `t__4 := str_fz_schar(block_of(t__5), offset_of(t__5), offset_of(v_buf__0) + 4) - offset_of(t__5)` (end bare) and
   the row right above it is `... (k < (offset_of(v_buf__0) + 4))) ==> acc(..., wildcard)` (end as the operand of `<`: one pair of parentheses). My rule compared the two
   strings for equality (the il-analyst's hand text had parentheses in both). Now: the row's end equals the binding's end **or** `"(" + binding end + ")"`; the end is
   still read token by token by `str_fz_end_problem`. Twin: `StringAtomTests.test_the_end_of_the_permission_row_is_the_bindings_end_with_at_most_the_one_pair_of_parentheses_the_printer_adds`
   (clean: the binding with the pair too, the row without it; refused: the binding's end alone changed, two pairs on the row, a pair around a part, an unbalanced end).
2. **A user's `CERASTES_CHECK(s[cerastes_strlen(s)] == 0)` in C++** (`str_term_index.c.c++20.vpr:222`; the C23 text prints `((... == 0) ? 1 : 0) != 0` and was never refused).
   The line is `assert loc(block_of(v_s__0), offset_of(v_s__0) + sl_s__0).v_schar == 0`: the text of a terminator row, over the *local* `v_s__0`, which B5 refused ("neither the return row ...
   nor a call's temporaries"). Now accepted only when: it is the terminator shape (not the nonzero one), the pointer is a `v_<name>` local that a `var v_<name>: Ref` line of the same
   method declares above it, and the ghost length is a ghost formal of the method. It is a plain `assert` (checked, never assumed) and no atom row, so no decision of
   the atom rules depends on it. Twins: `test_a_users_check_of_the_terminator_is_a_plain_assert_over_a_local_and_a_ghost_length_of_the_method` (clean over `v_s__0`; refused: the
   formal pointer `p_s__0`, an undeclared local, a local declared below, another ghost length, a temporary pointer, the nonzero row over the local, a `p_x__0`) and
   `test_a_terminator_shaped_assert_over_a_temporary_with_a_ghost_length_of_the_method_is_refused` (`t__1` with `sl_s__0` in `f_tail__2`).
No other rule changed. The module docstring's "Strings" paragraph says both.

## 2. The fixtures: replaced by the emitter's own text

`scripts/testdata/part_s/` now holds, byte for byte, the c23 regeneration (`build/m4.6/s2/b1/vpr/tests/memory/`) **and its real position map**:
`str_array.vpr` (= `str_call_array.c`: `f_my_strlen__0`, local-array calls, `f_from_array__1`), `str_offset.vpr` (= `str_call_offset.c`: the own-string cases, `f_tail__2`, its `__wf`),
`str_range.vpr` (= `str_call_range_reads.c`: `f_rp__1`), `str_owned.vpr` (= `str_upcase_caller.c`: `f_upcase__0`, `f_my_strlen__1`, `f_after__2`). The old `str_calls.vpr` and `str_owned.vpr` (+ maps) are deleted
(`rm`). Why four: no one emitted test holds all the cases the old hand-built file held.
- `test_lint_viper.py` `StringAtomTests`: base programs retargeted (`ARRAY`, `OFFSET`, `RANGE`, `OWNED`; method names, temporaries (call: pointer `t__5`, ghost `t__4`, count `t__6`, amount `t__7`; own string: ghost `t__0`, pointer `t__1`)); new
  `test_the_emitters_own_programs_are_clean_with_their_own_maps` (each fixture with its **real map**: clean). `string_map` (proxy maps for mutants) kept: a mutant moves lines.
- `test_lint_mutate.py` `StringClassTests`: the four fixtures in the corpus; counts per class pinned per fixture (`str_offset` 10/5 etc., `str_array`/`str_range` 2/1, `str_owned` 4/3), head-edit line 29.
- Not in the emitter's tests (kept as built copies of the emitter text): the bodyless trusted string method (the tests make it with `bodyless_copy`), `unsigned char` strings (an emitted `str_char_types` program is in the b1 corpus and lint-clean; no fixture over it).

## 3. Twin of the lint itself (the mutation check of the new rules) [R]

`build/m4.6/s2/lint-owner-2/mutcheck.py` (the predecessor's, refreshed copy `lint-owner-2/mut/`): weaken one condition in a private copy, run the batteries.
New mutants: NEW-P binding off (killed), NEW-P end off (killed), NEW-P end "any pair" (`strip("()")`; killed), user check: declaration off (killed), terminator-only off (killed), `v_` local off (killed, after the second twin was added; it survived before), 
**ghost-length-of-the-method off: survived** (`mutcheck-new.log`): redundant, not a gap: B6's name-scope rule already refuses any `sl_*` word in a method that does not hold it as a formal, so the same edit is refused whichever rule sees it; the condition is kept as the second line of defence. The predecessor's 55 of 57 killed stand (rules unchanged).

## 4. For Audit BL and the orchestrator

- The widest thing I added is rule change 2: a hand-written plain `assert` of the terminator shape over any declared `v_` Ref local and any ghost formal of the method passes. It is an `assert`; it cannot assume anything.
- Rule change 1 accepts the row's end in two spellings of one term; a different end is still refused (twin).
- `exists` is confined as before (B2); a second `str_fz`, a block differing by one character, a ghost no `t__` binding writes: unchanged and unaffected (the 47 string tests in `StringFzTests` / `ExistsConfinementTests` / `StringAtomTests` are the battery).
- `scripts/test_lint_viper.py`'s `MemoryModelTests` change from session 1 (the `exists` edit adds B2's problem) is still in the tree.
- Staged patch applied: **`scripts/viper_tokens/allowed.txt` is now modified in the tree** (kw exists + its header sentence); the orchestrator commits it with Part B's regeneration.

## 5. Not run

`scripts/check.sh`, the base-tree lint, `run_tests.py --check-headers` (no harness change; not run).

## 6. Files

Changed: `scripts/lint_viper.py`, `scripts/test_lint_viper.py`, `scripts/test_lint_mutate.py`, `scripts/viper_tokens/allowed.txt` (the staged patch). New (untracked): `scripts/testdata/part_s/str_{array,offset,range,owned}.vpr{,.map}` (replacing the two old fixtures). Scratch: `build/m4.6/s2/lint-owner-2/`.
No process of mine is running. State: `build/m4.6/s2/lint-owner-2-state.md`.
