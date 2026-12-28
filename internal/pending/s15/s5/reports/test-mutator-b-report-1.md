# test-mutator-b report 1 (S15 session 5): the drafts against item 10 as amended (draft 2), the tutorial's examples

**Outcome: both done.** Part M drafts NOT run through the verifier (step 3 waits for `FIX-READY`).

## 1. Drafts: `$S/test-mutator-b/m/` (27 positives, 116 negatives; `$S/test-mutator-b/gen2.py` = the old `gen.py` + `gen2_tail.py`; the old `$S/test-mutator/m/` is left as it was)
[R] `native2.sh` `fail=0`: positives compile `-Wall -Wextra -Werror` under gcc, g++, clang, clang++ (gcc is 15 here, not the harness's 16), those with a `main` exit 0; negatives pass `-fsyntax-only`. `parse.sh`: the front end exits 0 on every draft, its only warnings are listed in headers (the `pick` one removed). Every positive has an `error` twin. Every tag and line of a refusal that the record does not name is a guess (question 160).

Changed by the amended rule [I]:
- 1546: `const_mem_local_array` and its 4 twins and `reject_memset_element` dropped; 6 refusal pins instead (`reject_array_{local,global,member,owns_range,reads_range,heap}`).
- Duplicate check, early: `reject_memset_{param,static}` dropped (same byte-range row as `_local`).
- UNSURE settled, expectation unchanged: `lend_owns_forgets` (`check`), `lend_member_owns_const` (`permission`), `reject_goto`/`_case` (item 2). `reject_cpp_heap`'s tag still open.
- New: `const_object`, `const_array` (newly accepted whole-`const` objects had no draft), `kinds`, `rows`, `two_atoms` (same object twice), `two_atoms_heap` (C), `two_atoms_result` (no body: `check(q != &x)` must fail), `two_atoms_return_same`, `heap_keeps`, `lend_named`, `nested_owns_const_member`, `array_owns_range`, `loop_owns_{local,param,block}`, `pred_node`, `global_extern_cpp`; refusals: node objects (C local, global; C++ type), `const` member `owning`/marked, `must_init`, `ref_to_uninit`, compound literal, own initializer, `_Atomic`, C++ `owns_block`.

Watch at the first run [I]:
- `two_atoms_return_same`: the function keeps the block token of `owns_block(a)`, so a `leak` row may stand beside or in front of the difference row; if so the twin does not isolate that row.
- `pred_node_fold_owns`: `owns(*n)` lacks the block token with or without a `const` member, so it pins the record's sentence, not the const share.

## 2. Tutorial: six files `doc/modules/ROOT/examples/tutorial/constants_{table,table_error,local,local_error,find,find_error}.c`
[R] All six pass the harness in both modes, positives native-ok under clang and GCC (run 1: 20 passed 8 failed = native-ok of `table` and `local`, unused variables; after the fix, those two rerun: 16 passed 0 failed). `check_doc_examples.py` 0 problems, `--check-headers` 140/140. Binary `f93d1026` (BUILD-READY). No list in `tests/README.md` names single tutorial examples: unchanged.
- Differs from your drafts in one line each: `constants_table.c` ends `return total == 100 ? 0 : 1;`, `constants_local.c` ends `return a >= b ? 0 : 1;`.
- **Your page `pages/tutorial/constants.adoc` needs new line numbers:** table_error error 17 -> 19 (lines 26, 35), its note 15 -> 17 (line 36); local_error 21 -> 23 (lines 53, 62); find_error 28 -> 30 (lines 88, 97).

**Counsel calls:** none. Nothing of mine is running.
