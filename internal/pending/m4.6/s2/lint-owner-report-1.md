# lint-owner report 1 (M4.6 session 2, Part B): the lint's string rules B1 to B7, written and unit-tested

Written 2026-12-16 ~05:35Z. Claims: [R] = read in code or output produced this session (file or command), [I] = inferred.
Every lint run used `CERASTES_JOBS=1`. No `src/` or `include/` file was touched; nothing committed; no process left running except
the baseline lint run named in section 6 (stopped before hand-back if it has not ended).

## 0. Outcome

1. **B1 to B7 are written** in `scripts/lint_viper.py` against the il-analyst's `build/m4.6/s2/part-b-vir.md` (the agreed
   interface; it differs from session 1's plan in three places that I followed, section 3). Each is positive identification with a
   battery: `StringFzTests`, `ExistsConfinementTests`, `StringAtomTests` (20 + 5 + 18 = 43 tests, `scripts/test_lint_viper.py`), the lint_mutate
   classes `string-*` (11, `StringClassTests`, `scripts/test_lint_mutate.py`) and `StringTokenTests` (`scripts/test_viper_tokens.py`).
   [R] `test_lint_viper.py` complete: 2322 tests OK (`build/m4.6/s2/lint-owner/full2.log`, 912 s); the three edits after that run
   (nearest-assignment rule, indentation, the nested-block test) were re-run with `StringFzTests ExistsConfinementTests
   StringAtomTests MapFormatTests`: 54 OK; `test_lint_mutate.py` 63 OK (`mutate-tests.log`) and `StringClassTests` again 4 OK;
   `test_viper_tokens.py` 121 OK, 1 skipped (the corpus test needs `CERASTES_TOKEN_CORPUS`).
2. **A twin of the lint itself** (the briefing's "a twin for the harness"): `build/m4.6/s2/lint-owner/mutcheck.py` weakens one
   condition of one rule in a private copy and runs the batteries: **55 of 57 applicable mutants killed** (`mut-b5.log`: 49 killed, 2 survived, 2 no longer applicable;
   plus the six re-run mutants, all killed; the two not applicable are re-run under their new text: B3 subtrahend, B6 pointer tie); the two survivors are
   equivalent and named in section 5.
3. **Part A needs no change and Part B's existing programs are untouched**: `masked_source` returns a `PreludeBlocks` (the `sq_`
   flag and the `str_fz_*` blocks present) instead of a bool; its three other call sites were updated; an ordinary file lints as before
   [R: the full suite, above]. The baseline regeneration's lint is in section 6.
4. **One staged change the orchestrator must place** (section 4): `kw exists` in `scripts/viper_tokens/allowed.txt`. It is NOT in the
   tree. Apply it in the commit that regenerates the first program printing `str_fz_*` (the corpus test fails for an entry nothing uses).
5. **The proof is not done and cannot be**: no regenerated Part B Viper exists. The text I tested is the il-analyst's hand-emitted,
   Silicon-verified Viper (`scripts/testdata/part_s/`, section 2). Expect small differences when the emitter prints it (section 7);
   each is a one-line regex change plus its twin.

## 1. The rules, as built

| rule | where | what it accepts (everything else is refused) |
|---|---|---|
| **B1** (G) the blocks | `STR_FZ_TEMPLATE`, `STR_FZ_TEXTS`, `STR_FZ_BLOCKS`, `string_blocks`, `masked_source` | `function str_fz_schar` and `function str_fz_uchar`, each at most once, at the top level, 11 raw lines equal to the S61 text renamed and **without the comment line** (no blank line, no trailing space); a block that differs is refused whole at its first difference; a second copy, a `str_fz*` name that is neither, a declaration of another kind with a block's name, a declaration nested in a method or a domain, a name that is not applied, a field of a receiver: refused. Equal blocks are blanked to every other rule (their `forall`, `exists`, `wildcard`, recursion). |
| **B2** (G) `exists` | `EXISTS_WORD_RE`, in `lint_str_fz_applications` | the word stands on no line of the code view outside the blanked blocks (a comment, a glued name `existsx`, `x_exists` are not the word; `0exists` is the older digit-glue rule's). Beside the token table's entry (staged). |
| **B3** (G where, R what) | `STR_FZ_BIND_RE`, `str_fz_end_problem`, `lint_str_fz_applications` | an application of a block's function in a file that holds that block in its fixed text, only as `t__<k> := str_fz_<cell>(block_of(R), offset_of(R), E) - offset_of(R)` alone on a line of an ordinary method's body (not `__wf`, not `program_start`, not the header, not a function), indented by an even number of spaces (a nested block); `E` a pure integer term read token by token (integers, names, `offset_of(X)`, `len(block_of(X))`, `len(GB_g())`, `+ - *`, grouping parentheses); R names one pointer in both arguments and the subtrahend. |
| **B4** (G, map) | `APPLICATION_ID/CATEGORY/MESSAGE`, `application_rows_problem`, `MAP_ERROR_IDS` | the id `application.precondition` is a map id (it was refused by `parse_map` as unknown); the one line that may carry it is an accepted B3 binding line, with exactly one entry: that id, category `out-of-bounds`, the message `the buffer passed as a string is not shown to hold a terminator` (record 0075 item 6 (iii), verbatim), no note, no `[reason]`; every other line is refused; a binding line with no entry is refused. |
| **B6** (R/G) ghost formal | `lint_string_atoms` | `sl_<stem>: Int` after a `p_<stem>: Ref`, after every ordinary formal and before the `amt_<k>: Perm` formals (section 3.1 of the interface), once per pointer; in a `__wf` method only when the base method has it; never a result, local, field, predicate, function formal, domain function or label; never on `program_start`, `alloc_*`, `zero_arr_*`; any `sl_*` word in a method that does not hold it as a formal is refused. |
| **B5** (G for bodyless, R for bodied) the atom | `lint_string_atoms`, `STR_*_RE`, `str_*_text` | for each `sl_<stem>`: in `requires`, **once each**: the bound row `(0 <= SL) && ((SL + 1) <= 18446744073709551615)`, the terminator row, the nonzero row (cell field read off the terminator row; the value-permission row of the same pointer at the count `(SL + 1)`, with a `Perm` formal of the method for a read atom and no amount for an owned one); in `ensures`: the bound row never; the terminator and nonzero rows once each for an owned atom that is given back (the `ensures` atom of the same kind), neither for a read atom (item 5) and neither for an owned atom given back nothing; in a `__wf` method the bound row once and nothing else of the three. A row of these shapes anywhere else (another pointer, length or cell, a copy, a method with no ghost formal) is refused. The nonzero rows are excluded from the 0059 quantifier rule once read here (`view_lines`). |
| B5 asserts | same | at a return: terminator and nonzero rows over the method's own owned pair (same pointer, length, cell); at a call: over temporaries `t__a`, `t__g`, followed by the call of a method that takes `t__a` at the pointer and `t__g` at the ghost length of the same parameter, with the callee's cell. Dropping them is no lint matter (the callee's `requires` are exhaled at the call: interface G1; a test pins that dropping is not refused). |
| **B6 at a call** (R) | same | the argument at each ghost formal is a `t__<k>` whose **nearest assignment above the call** is the binding of that pointer: a B3 line over it or `t__g := (offset_of(P) + SL) - offset_of(t__a)` (NEW-GO); a literal, the caller's `sl_*` itself, an expression, a later write of the temporary, a binding for another pointer: refused; argument count checked. |
| NEW-P | `STR_PERM_ROW_RE`, `StringRows` | the one `assert forall ... acc(loc(block_of(T), k).v_F, wildcard)` of a method body, right above the binding line of an application over the same temporary, end and cell; map entry exactly one `assert.failed[insufficient.permission]`, category `permission`. This is the only `wildcard` the lint admits in a body outside 0061's `forall q<j>` rows. |
| **B7** (R) | none | NEW-Q (`assert !((offset_of(t) < offset_of(P)) || ...)`), NEW-B and the count temporary are plain `assert`s and assignments, never assumed, not read by any quantifier rule: no rule, recorded here so nobody builds one. |

Source layout: `scripts/lint_viper.py` (string section before "Part L"), module docstring paragraph "Strings".

## 2. Tests and fixtures

- `scripts/testdata/part_s/str_calls.vpr` and `str_owned.vpr` (+ `.map`): the il-analyst's `b_ok1.vpr` and `b_ok2.vpr`, hand-emitted from the
  emitter's text and verified by Silicon (9.9 s, 9.2 s); `str_owned` minus two loop invariants of the S61 style, which the real lowering
  writes in 0061's form; `f_tail__wf` renamed `f_tail__2__wf` (the il-analyst's file had a typo that made it the `__wf` of no method). Line 1 of
  each says what it is. Lint-clean. **To be replaced by the emitter's own text at the proof** (the maps are proxies built by `string_map`).
- `StringFzTests` (20): clean programs, constants against the S61 text, every line of each block deleted/duplicated/swapped/commented/
  trailing-space/blank-line, 26 token edits per cell, the other cell's field, added clauses, a second copy, a split block, a renamed block,
  names outside, a block in a domain or a body, both blocks and the `sq_` block in every order, binding lines of 20 other shapes, the
  end term (16 non-terms), positions that are no binding (assert, requires, ensures, bodyless ensures, invariant, measure, function body),
  non-ordinary methods, entries (8 wrong ones, each other line kind, no entry).
- `ExistsConfinementTests` (5): `exists` in 17 positions, comment and glued names, digit glue, the blocks. A pre-existing test
  (`MemoryModelTests.test_an_altered_axiom_body_is_a_problem`) changed its count: the mutant `forall` to `exists` of an axiom now has the
  axiom's two problems plus B2's; the verdict is unchanged (refused). `MapFormatTests` now says the id IS a map id that one line kind may carry
  (it pinned the opposite; session 1's report predicted this).
- `StringAtomTests` (18): each row of the atom edited 30 ways in a bodied read method, in a bodyless trusted copy and in the owned method
  (+8 owned-only), the ghost formal (9 head edits, scope, `__wf`), the call group, the ghost-length writes, the return rows, NEW-P and its map entry.
- `StringClassTests` (4) and the `string-*` classes of `lint_mutate.py`: bound dropped/`<`/32-bit maximum, terminator dropped/moved/`!=`,
  nonzero dropped/reach/`==`, count short, formal dropped; 37 + 28 mutants on the two fixtures, all refused; a blind lint is not.
- `StringTokenTests` (3) in `test_viper_tokens.py`, run with the real table and with the entry in memory (section 4).

## 3. Where I followed the il-analyst's file and not session 1's plan (each changes only my rule text)

- the ghost formal sits after all ordinary formals and before the amounts (plan: right after its pointer);
- the bound row is a prologue row of the method (and of `__wf` and a bodyless method's `requires`), not part of the atom's group; the call asserts it as an
  `internal` row (plan B5: in the group);
- the ghost of case (ii) is `(offset_of(P) + SL) - offset_of(t)` under NEW-Q over the bound value, not `sl_p - i` with `0 <= i && i <= sl_p` (record text).
  **The record's words and the interface differ; the il-analyst asked the orchestrator for a word (his open points 2 and 3). I implemented the interface.**
- NEW-P (the marked wildcard row before each application) is the il-analyst's addition; **if the orchestrator declines it, the NEW-P rule and its tests go
  with it** (`STR_PERM_ROW_RE`, `StringRows.wildcard`, `perm_rows`, two tests).
- `str_fz`'s name and text: `str_fz_schar`/`str_fz_uchar`, the S61 text renamed, no comment line (the il-analyst agrees, section 3.5; `prelude.cpp`
  must print it byte for byte: `STR_FZ_TEMPLATE` is the constant to compare, and `StringFzTests.test_the_constants_...` compares it with the saved S61 files and with every
  `build/vpr/**/str_*.vpr` when a regeneration exists).

## 4. The staged token entry (needs the orchestrator)

`kw exists` is the one new token. It is **not applied**: `scripts/check.sh`'s corpus step fails for a table entry the corpus never uses
(`test_viper_tokens.py` `test_the_corpus_of_the_table`), so the entry must enter in the commit that regenerates the first program printing a block,
not in Commit 1. Patch: `build/m4.6/s2/lint-owner/commit2/allowed-exists.patch` (`git apply`; it also updates the file's header comment). The tests pass in both states
(`StringTokenTests` says what the real table does either way; the count pin is `42 + ("exists" in kw)`, 32). [R: applied, ran `StringTokenTests AllowListTests`, reverted.]
Until then, `lint_viper.py` run with the token check refuses a printed block as "`exists` is not in the allow-list": that is intended and is the order the proof needs.

## 5. Survivors of the twin of the lint, and why they are redundant

- B3 "one application per line" (`len(STR_FZ_IDENT_RE.findall(code)) != 1`): equivalent, the binding regex has no call in its argument grammar, so a second name cannot match it.
  Kept as belt and braces.
- B4 "no `[reason]` bracket" (`e.expected_reason`): equivalent, `parse_map` refuses a reason on any id but `assert.failed` before the rule runs.
- Not a lint rule on purpose: the `assert`s of a call (NEW-T, NEW-N, NEW-B, NEW-Q) can be dropped by a wrong encoder without the lint noticing; Silicon exhales the callee's
  `requires` at the call whatever the lint says (interface G1). A test pins "dropping is not refused" so nobody adds a rule that would only hide a real one.

## 6. Processes and the baseline lint

[R] `CERASTES_JOBS=1 python3 scripts/lint_viper.py build/m4.6/s2/base/vpr` (the session-1 baseline regeneration, 10,738 files, token check on, the new rules in):
**`lint_viper: 10738 files clean`** (log `build/m4.6/s2/lint-owner/lint-base-vpr.log`, 20 minutes at one job on a loaded machine). So the new text rules refuse nothing of
today's output. Not run: the self-test directory (`build/m4.6/s2/base/selftest`, 4457 + 1170 files), the token corpus test, `scripts/check.sh`: Part B's proof (report 2).
No process of mine is running.

## 7. What will change when the emitter prints the text (expected, [I])

- the `END` argument of NEW-GF printed without parentheses (the il-analyst's fixtures have them): both accepted.
- the `__wf` text of a string function (the fixtures hold `f_tail__2__wf` only): B6 and the bound row are read there; the rest of its rows follow the older rules.
- the wording of NEW rows' messages (the interface says the encoder may refine): only B4's message is pinned (the record's); the others are not read.
- a `unsigned char` string, a global or `static` array root and a bodyless trusted string method printed by the emitter have not been seen: the tests build them from the schar text.
- `lint_mutate`'s "ROWS NOT READ" note counts the 6 clause lines of each `str_fz_*` function in a file (they belong to no method): six per file that holds a block. The
  note is informational (it was never a failure); I left `row_coverage` alone.

## 8. Questions for the orchestrator

1. Apply `allowed-exists.patch` in Part B's regeneration commit (section 4). Yes/no on keeping it staged until then.
2. NEW-P: build it (the interface's recommendation) or drop it (section 3). The lint follows whichever you say.
3. Case (ii)'s ghost and row: the interface (value-based) or the record's text. Same.
4. Session 1's report §0.5 still stands: Part H needs lint changes (a counted `calloc` view with the zero line, character elements in the counted `malloc`/`free` view,
   `ARRAY_VIEW_SUFFIXES`, `array_view_problem`, four tests); the plan assigns the lint-owner to B, C and M only. Assign it.
5. `STR_SIZE_MAX` is the 64-bit `size_t`'s maximum (`18446744073709551615`) only; a target with another `size_t` would be refused. The lint knows no other target today.

## 9. Files

Changed: `scripts/lint_viper.py`, `scripts/test_lint_viper.py`, `scripts/test_viper_tokens.py`, `scripts/lint_mutate.py`, `scripts/test_lint_mutate.py`.
New: `scripts/testdata/part_s/{str_calls,str_owned}.vpr{,.map}`. Scratch: `build/m4.6/s2/lint-owner/` (`mutcheck.py`, `lintfix.py`, `commit2/`, logs).
State: `build/m4.6/s2/lint-owner-state.md`.
