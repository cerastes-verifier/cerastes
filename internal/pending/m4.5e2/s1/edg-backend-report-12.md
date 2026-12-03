# edg-backend report 12 (Task 8: Flips P's flip proof), 2026-12-02

## Tree and lane
**refs/tmp/e2-fp1** (parent b1344a78) = e2-j2's tree with `src/vir` and `src/viper` replaced by refs/tmp/e2-il15 (5207b0935b; il15 differs from il14 only in `src/vir/lower.cpp` (+33/-4) and `src/viper/selftest_cases40.inc` (+64); nothing else in the tree differs from e2-j2). Shipped to **lane edg** (HEAD 2e53c4a8af, `git status --short` empty), built (50 s). Lane work untouched (held; `e2-j2-regen` kept there). The j2 outputs were copied into lane edg (`build/e2-j2-regen`, `e2-j2-vir`, `e2-j2-rej.txt`).
Runs (lane edg, -j 4): `regen_vpr.py --out build/e2-fp1-regen`: **7708 expected, 7708 written, 0 missing** (84 s); `cerastes-vir-selftest build/e2-fp1-vir`: **3698 lowering cases (j2: 3695; the 3 new are `e2a_flipsp_member_one_past_the_end`, `e2a_flipsp_read_one_past_the_end`, `e2a_flipsp_write_one_past_the_end`), 637 rejection cases, 0 problems**; `rejections.py --base build/e2-j2-rej.txt`: see (4).
Comparison tool: build/m4.5e2/edg/fp1-compare.py (also `~/cerastes-e1e2/edg/build/e2-fp1-compare.py`): per file, `.vpr` byte equality; per `.map` line, new line with the clause removed equals the old line, same line count.

## (1) No .vpr differs, in either corpus
Regen corpus: 15416 files in each tree (7708 programs, .vpr + .map), none only in one tree, **0 `.vpr` differ**. VIR corpus: 7390 old files, 7396 new, **0 `.vpr` differ**; the only new files are the 3 `e2a_flipsp_*` cases (6 files).

## (2) The inverse rule, every changed .map line
- Regen corpus: **2849 `.map` files changed, 7031 lines changed, 0 lines not explained.** VIR corpus: **562 files, 1016 lines, 0 not explained.** No line count differs in any file; no changed line differs outside its message field.
- **One thing the rule as you stated it does not cover literally, which I flag before you use the count:** 59 of the regen lines (in 39 files) and 228 of the VIR lines (in 129 files) carry the clause WITHOUT backticks: ", or the pointer may be one past the end of its object" (the subject is the words "the pointer", not a spelled `p`; these are `reads/writes the object the pointer points to without owning it: the object it points to may have ended` rows, the rows whose place has no spelled pointer expression, e.g. `call_result_place.c` L19/L20, `cell_store_then_read_and.c`, `compound_store_address.c`, `cond_address_store.c`, and 129 VIR cases such as `arr_scope_exit_returned`, `e1e2d_load_array_write`). My first run, with only the backtick form, listed these 59 + 228 as unexplained; with the second spelling accepted (the same clause, subject "the pointer") **every changed line is explained, nothing else changed**. Record 0065 item 3 says "where `p` is the pointer expression ... spelled as the row's message spells it", which is what these are, but if you meant only the backtick form, these 287 lines are the ones to look at (list: run the tool with only `CL`).
  Split: regen 6972 lines backtick form + 59 lines "the pointer" form; VIR 788 + 228.

## (3) Test files whose .map changed (the regeneration's), for the test-mutator's 200-file sample re-run
**1336 test files** (each in both modes unless a file is single-mode) plus **134 doc example files**:
- by directory: `tests/memory` 584, `tests/memory/negative` 689, `tests/memory/verifast` 9, `tests/vlibc` 19, `tests/vlibc/negative` 28, `tests/long/memory` 1, `tests/long/memory/negative` 6 (**none under `tests/scalar` or `tests/annotations`**).
- lists: `build/m4.5e2/fp1-changed-tests.txt` (1336 paths), `build/m4.5e2/fp1-changed-docs.txt` (134 paths), per-`.map` counts `build/m4.5e2/fp1-maps-regen.tsv` (2849 rows: `<entry>.vpr.map<TAB><changed lines>`) and `fp1-maps-vir.tsv` (562 rows); the same files in the lane's `build/`.
- **Doc examples (the doc examples' maps change too): 134 files** under doc/modules/ROOT/examples: `memory` 83, `tutorial` 24, `error-messages` 12 (e.g. `permission_error.c`, `permission_fixed.c`, `null_dereference_error/fixed.c`, `invalid_free_error/fixed.c`, `leak_error/fixed.c`, `postcondition_must_init_error/fixed.c`, `unsequenced_error.c`), `annotations` 9 (`annotations/locals/{marked_global,marked_local,owning_*}.c`, `marked_field.c`, `not_invalidating*.c`), `verifying` 6. The full list is the file above.

## (4) rejections.py --base build/e2-j2-rej.txt
2748 runs, 4192 lines: **"identical to build/e2-j2-rej.txt"** (no difference; exit 0).

## The new baseline
Part B's joined proof compares against e2-fp1's outputs, in lane edg: **`~/cerastes-e1e2/edg/build/e2-fp1-regen/`** (7708 programs, `.vpr` and `.vpr.map`), **`~/cerastes-e1e2/edg/build/e2-fp1-vir/`** (3698 cases), record `~/cerastes-e1e2/edg/build/e2-fp1-rej.txt`. Nothing is deleted. Disk: the account was at 175 G of 290 G at the last check.
