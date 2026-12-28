# test-mutator-3 report 1 (S18 session 1, briefing steps 1 to 3 and the two added messages), 2026-12-27

W = `.claude/worktrees/s18`, S = `W/build/s18/s1`. [R] = output or code of this session; [I] = inferred. Counsel calls: none.

## Outcome
- Step 1 done: the 34 H1 rejected tests have `// twin:` lines. [R] `--check-headers` over `tests/annotations` and
  `tests/memory`: 10451 of 10451 ok, 0 orphans. No file of an older test is touched (`git status`).
- Step 2 done on **h1c**: [R] **233 passed, 0 failed, 0 skipped**, native-ok clang 42, GCC 42; 83 files (all
  `own_text_*` of `tests/annotations` and the two `includes_first_*.c` page examples), `-j 2`, 78 s. `build/cerastes`
  = `frozen/h1c/cerastes`, sha256 first 16 6e7d7da5cf1b8971, before and after. Log `test-mutator-2/out/harness-h1c.log`.
  (A first run on h1b had finished before the hold arrived: 202 passed; superseded.) The harness wrote `build/vpr`
  (44 files): a Viper lint must not read it as the corpus's.
- The new H1 tests (messages 2 and 3) are **in `tests/annotations`**, uncommitted.
- Step 3 done in drafts only (`test-mutator-2/drafts/tests/memory/`, generator `gen2.py`): NOT in `tests/memory`.

## H1 changes (`test-mutator/gen.py`)
| test | expect | on base | linked with its `b` |
|---|---|---|---|
| `negative/own_text_false_include_define.c` | L8, the `# /*/` line, + warning `nested_comment` | verified | exit 1 (gcc, g++) |
| `negative/own_text_false_include_undef.c` | L9, the same | verified | exit 1 (gcc, g++) |
| `negative/own_text_false_include_call.c` | L9, the same | verified | no link: include in macro arguments |
| `negative/own_text_false_include_raw_string.cpp` | L8, the `# /*` line | verified | no link, the same |
| `negative/own_text_literal_hides_comment.c` | moved to L9, the `#include` line (two readings) | | |
| `negative/own_text_skipped_literal_hides_comment.c` | moved to L9, the `#endif` line, **not counsel's L11** (the build) | | |
| `negative/own_text_raw_string_hides_comment.cpp` | unchanged, L8, the `DROP(` line | | |
| `own_text_literal_in_define.c` | the literal is now `'/*'` | verified | |
| new `own_text_literal_after_blank.c` (`0 '$ /* '`) | verified | verified | |
| new `own_text_digit_separator.c`, `own_text_apostrophe_comment.c`, `own_text_quote_literals.c` | verified | verified | |
- [R] Each rejected one is ONE error. The `b` halves verify on base and h1c accepts them (hook).
- **The three false-include `.c` tests also print the front end's "nested comment" warning** (the `/*` of `# /*/`
  stands inside the comment that compilers read), so each has a `frontend-warning nested_comment` line.
- **An apostrophe in `#error` must be paired:** [R] h1b refuses `#error you can't` under `#if 0`
  (`preprocessor_state_change`, "an unterminated character or string literal"); the test has `#error it's the user's`.

## Step 3: H2 drafts, all on the base (no rule) verified with Silicon, `b` halves too
| `negative/own_text_structure_*` | expect | modes | linked plain / ASan |
|---|---|---|---|
| `by_value_param` | L7 | both | exit 1 / 1 |
| `by_value_result` | L7 | both | 139 / 1 |
| `by_value_type` (contract type) | L7 | both | 1 / 1 |
| `by_value_class.cpp` | L7 | c++20 | 1 / 1 |
| `by_value_member` | L7 | both | 139 / 1 |
| `row_unsized` (the definition gives `[5]`) | L8 | c23 | 0 / 1 stack-buffer-overflow |
| `row_caller` (the caller redeclares with `[2]`) | L8 | c23 | the same program |
| `row_vla` | L8 | c23 | 0 / 1 stack-buffer-overflow |
| `row_nested` | L8 | c23 | 139 / 1 stack-buffer-overflow |
- Must-verify: `out_pointer`, `member_cell`, and `row_bound` (the header writes the bound: the way out of the rows).
  [R] verified on base in both modes, `-Wall -Wextra -Werror` clean (gcc, clang, g++, clang++).
- **`tests/memory` asks an `error` twin of every positive, and the earlier H2 drafts had only `rejected` ones:**
  13 `*_wrong.c` added (one per positive; [R] each exactly one error on base, in each mode of its positive).
  Also 8 earlier rejected drafts lacked `twin:` lines; added.
- `test-mutator/drafts/tests/memory/negative/contract_incomplete_in_header_defined_here.c` got its `twin:` line
  (expect L7 -> L8; a draft, never in `tests/`).
- [R] Scratch tree with all memory drafts over `tests/`: `--check-headers` 9362 of 9362 ok. [R] h1c accepts all 97
  memory-draft runs (hook): Part H1 refuses none of them.
- Now 28 rejected, 13 error twins, 13 positives, 40 headers.

## Not run
Step 4 (no `frozen/h2b` yet); the harness on any memory draft; `run_contracts.py`; `check_doc_examples.py`.
I did not run the new H2 drafts on h2.

## To copy into `tests/memory` on your word
`test-mutator-2/drafts/tests/memory/{own_text_structure_*, negative/own_text_structure_*, headers/own_text_structure_*}`
and `test-mutator/drafts/tests/memory/` (`contract_incomplete_in_header.c`, its `_requires` and `_defined_here` tests,
`headers/incomplete_widget_private.h`; NOT `headers/incomplete_widget_contract.h`, an unchanged copy).
