# lint-owner-b, report 1 (S14 s1): the lint of Part K (K1), record 0077 item 13

**Outcome: built; the emitted text of Part K lints clean; no contradiction with the record that needed a stop. Two choices for your eye (section 4).** [R] = run or read this session.

## 1. Files (in $W, mine; `scripts/check.sh` in the diff is il-analyst's)
`scripts/lint_viper.py` (`lint_kept_walks` and its readers, the lexical gates read the file as written, `KIND_IDS` package/apply, docstring), `scripts/viper_tokens/allowed.txt` (+`package`, `apply`, `--*`),
`scripts/lint_mutate.py` (11 `kept-*` classes), `scripts/test_lint_viper.py` (`KeptWalkTests`), `scripts/test_lint_mutate.py` (`KeptClassTests`), `scripts/test_viper_tokens.py` (`WandTokenTests`; two word lists),
`scripts/testdata/part_k/` (NEW: 7 programs, the emitter's own output from `il-analyst-l-b/bin`, no Silicon; regenerate with `lint-owner-b/fx.sh`).

## 2. What it accepts (positive identification; every other `package`, `apply`, `--*`, `lhs`, `perm(acc(`, `PW_`, `pgw_`, `w_<k>_<n>` is refused)
- Wrapper: `predicate PW_<P>(x: Ref)` with exactly `acc(PL(x), write) && ((x != null) ==> acc(lvloc(block_of(x)).lv, write))`, once, walked by a method.
- Ghosts `w_h_n`, `w_p_n`, `w_c_n`: declared once, all three; `:= null` once at the method's start and once at the top of each loop around the walk, nowhere else.
- Entry `w_h := v` + `package W(v, w_h)` (no script, only rows and the label before the `while`); `invariant W(v, w_h)` = the last invariant that takes a permission; the loop's one unit is `PL(v)`; `w_p := v` first.
- Step `if (v != w_p) {`: rows naming no predicate and no separation; THE LINK ROW with exactly the links the loop's assignments pass (read from the loop: `v := v->m` directly or through locals, else refused);
  the nested blocks of every link or none, no empty-instance fold at the root (read by `read_fold_block`); the held rows in member order; last the liveness row of `w_p`; `package` with the four-line script; `}`.
  Stands right before the leak rows of the back edge, or before `w_c := v` with a `goto` after it.
- Jumps out of the walk (all `goto` but to a label inside the loop, and but the test's `if (!(..)) { goto l_brk }`): step + `w_c := v`, in the block or, for a `return`, in its landing.
- Give-back: exactly the fold on demand over `w_c`, held row, liveness row, `fold PW`, `apply`, `unfold PW(w_h)`; after its loop, in no loop but those around the walk; at least one per walk.
- Item 6's rows by exact text at every back edge and end it names (the walk's own back edge has the wrapper row too); K1's row is the ordinary row's exemption for `w_h` (`(w_h != null) && (w_h != e)...`), before the ordinary row.
- Map: `package`/`apply`/`fold`/`unfold` lines `internal`; step rows `leak`; give-back rows `permission`; wand invariant `internal`; item-6 rows `leak`.
- 9a(4): nothing widened in the landing rules; only lines the kept rules accepted are blank there. 9a(5) unchanged and applies.

## 3. A hole in my own first draft, closed [R]
The lines of a step and a give-back are blank for the method rules; the draft also hid them from the lexical gates, so `assert .. inhale false` on a step row passed. Now the G rules (inhale/assume, `[`, digit-glued,
`define`, `axiom`, `new`) read the file as written (the `forperm` rows accepted by exact text are exempt from `[`), and each accepted row is one `assert` (no `:=`, `;`, statement word, brace). Tests: `test_no_statement_hides_on_a_line_of_a_walk`.
**For Audit KL:** look there first.

## 4. Choices for your eye
1. Item 3 says the wand is the last invariant before the measure. The emitter puts the measure's own obligation rows (a written `decreases`: `overflow`) behind the wand [R: `own_walk_limit_inner_advance.c`]. I read them
   as part of the measure (lower.cpp says so too) and admit behind the wand only invariants with no `acc(`, `--*` or predicate instance. Not soundness-relevant (they consume nothing). If you want the record to say it, one half line.
2. K1's row is emitted as `!=` conjuncts, not as `!(<exemption>)` as item 6 words it: the same condition; the lint derives it from the ordinary row and accepts only that form.

## 5. Admissions (nothing else found; rows that only Silicon or `viper_mutate.py` can see)
- WHERE a give-back stands (item 7); a second give-back further down; a `return` landing's give-back dropped while the loop's stands. Pinned: `test_what_the_text_does_not_say_about_the_place_of_a_give_back`.
- The non-predicate rows of the step before the link row, the liveness/sibling rows of the links, the rows inside the give-back's fold on demand: not compared with the predicate's body (a dropped one makes Silicon's `fold` fail).
- A `for(;;)` walk whose first jump is a user's `if (!x) break;` is read as the test (a dropped step there is not seen; a dropped step with its `w_c` line only).
- The fold on demand and the held rows before a jump's step are read by the base rules alone.

Sentence for `internal/notes/s9.md` (I write nothing under internal/): "The Viper lint cannot derive from the text where a kept walk's give-back stands (record 0077 item 7: the place is computed from the source's mentions of
the cursor): it reads the block's shape and that it stands behind its loop, in no loop but those around it; the place is checked by `viper_mutate.py` on the twins and the walk tests."

## 6. Proof [R]
- Part K regeneration (`il-analyst-l-b/regen`, copy `lint-owner-b/regen-k`): `16086 files clean` with the token check. It differs from `base/vpr` only in table T-K's 3 programs (6 `.vpr`); the base versions of those 6 lint clean too.
- 87 `.vpr` of the test-mutator's walk drafts from the final binary (positives and negatives; 6 programs rejected by the front end): clean. 5295 self-test Viper files (`il-analyst-l-b/st`): clean.
- Wrong variants whose fault is a shape: refused (mutants of `KeptWalkTests` and the 11 classes: step, script line, side swap, row dropped/weakened, give-back, package outside, LINK ROW dropped/weakened/re-aimed). il-analyst's `cut_a1_norow.vpr` is refused at the link row.
- `test_lint_viper.py`: 3004 tests, one process a class, 244 classes, all rc 0. `test_viper_tokens.py`: 125 ran, OK (1 skipped). `test_lint_mutate.py`: see the end.
- Run directly, not through `run_selftests.py` (it rebuilds `build/`). `run_tests.py`: not run.

## 7. Counsel calls
None.
