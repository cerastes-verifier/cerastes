Re-read HL2 (M4.6 session 6): lint-owner-h2's fix of HL's B1, B2, SF2, SF3
Snapshot: W/build/m4.6/s6/audit-hl2-wt (c58b161e). Diff read: git -C W diff refs/tmp/m4.6-s6-hl refs/tmp/m4.6-s6-hl2 -- scripts (4 files).
Time box: 18:10 to 18:23 EST (13 of 20 minutes). [R] = I ran it and read the output; [I] = inferred from the code or by argument.
W = /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6, A = W/build/m4.6/s6/audit-hl2-wt,
X = /tmp/claude-1000/s/148884288000/scratchpad/hl (HL's exhibits), P = /tmp/claude-1000/s/148884288000/scratchpad/hl2 (mine).
Line numbers are A/scripts/lint_viper.py unless said.

VERDICT: PASS. Blocking list: empty.

---------------------------------------------------------------------------------------------------
(1) B1: CLOSED
---------------------------------------------------------------------------------------------------
[R] HL's 13 B1 exhibits are all refused, the 4 controls accepted (P/ex-b1.out; P/run.sh, one lint per file):
    V1, V1x, V1r, V1rx, V2, V2b, V3, V3i, V3ix, V3m, V3mx ("not written with the emitter's own grouping"), V5, V5i ("its first clause
    is not the pointer's well-formedness as the emitter writes it"); C1x, C0r, C1rx, C3ix accepted. The four files that verified a
    false assertion at HL (V1x, V1rx, V3ix, V3mx) no longer pass the lint. I did not re-run Silicon on them (their Viper is HL's).
[R] Enumeration (P/regroup_enum.py, output P/enum-full.out, 302 s, one process, in-process against A's lint_views then lint_vpr):
    every single parenthesis edit (delete one pair; move one end of one pair to any token boundary; insert one pair) inside the first
    clause, inside the guard, and inside each quantified row, of 6 views: counted calloc of uchar + its whole-block free
    (part_h/emitted_st_hc_calloc_uchar_zero_read.vpr), counted malloc of int + free (heap_views/array_rows.vpr), the encoder's counted
    malloc of schar + free (part_h/emitted_heap_char_borrow_range.vpr). Equivalence judged by a parser of my own (Viper precedence,
    quantifier body maximal, `&&` flattened), not by the lint.
      51725 mutants: 51447 refused; 158 accepted and equivalent to the emitter's formula (redundant wrapping);
      30 accepted and not equivalent, 90 accepted that do not parse: ALL 120 are edits of the second clause's guard
      (character offsets 0 to 20: `!(res == null)` as `! res == null`, `(!(res) == null)`, `(!)(res == null)`, `()!(...)`, ...).
    No regrouping of a row, of a prefix conjunct or of the first clause that changes the formula is accepted.
[R] The guard forms are not Viper: Silicon on P/atk/H8_mi_guard_not_applied_to_pointer.vpr (`((!res) == null) ==> ...`) and
    P/atk/H8b_mi_guard_bare_not.vpr (`(! res == null) ==> ...`): "found incompatible type `Ref`, expected `Bool`" (37.14). The 90
    others carry an empty `()` or a dangling operator [I: syntax errors, not run].
[R] Two-step and cross-row shapes by hand, on 5 views (calloc uchar, malloc int, malloc schar encoder text, free int, free uchar),
    P/hand.py, P/hand.out, files P/atk/H*: conjuncts pulled out of the guard (1 and 8 of them), a nested implication, a row's
    antecedent curried, a row absorbing the next conjuncts (body bare, and body wrapped), the range row's upper bound outside the flag
    (`((D ==> (lo <= V)) && (V <= hi))`), the lower bound as a conjunct with no outer pair, `((0) <= k)` on one row and on all rows
    (the free view is then no array candidate), the first clause's `||` inside the `&&`: 60 of 60 refused. Control H0 (the chain
    rebuilt flat, every conjunct wrapped: the same formula) accepted, 5 of 5.
[I] Why it is complete: after 4919-4921 and 4958-4961 a view passes only if the first clause and every conjunct equal the emitter's
    text up to whitespace and an outer wrap; `_flatten_and` (4497) raises on a quantifier whose body would take the following
    conjuncts (a top-level `==>` beside a top-level `&&`); what stays free is whitespace, a redundant pair round a conjunct or a group
    of conjuncts, the association of the `&&` chain, and the guard's parentheses (no well-typed second reading of its 5 tokens).
    "none that both passes the lint and verifies a false assertion": none passes the lint with a changed formula, so nothing was left
    to give to Silicon.

---------------------------------------------------------------------------------------------------
(2) B2: CLOSED
---------------------------------------------------------------------------------------------------
[R] HL's 8 B2 exhibits refused (P/ex-b2.out): T1, T1b, T2b, T5, T5b, T5c, T6, T6b ("its tag does not end with a counted malloc
    view's own text"); T2, T3, T3b, T4*, stay refused; controls C0, C0i, C0m, C0n, C0s, C0u accepted.
[R] 17 reason variants of my own on T5c's file (int rows, encoder text), P/tags.py, P/tags.out. Accepted: the encoder's `int (4
    bytes each)` text, `signed int (4 bytes each)`, the self-test's `int` text (all true). Refused: the character record on an int
    view, `(1 bytes each)`, `(04 bytes each)`, `long (8 bytes each)`, `unsigned int`, `signed char` without the record, the self-test
    text of `long` / `signed char` / with record 0075, a trailing clause, the clause twice, no clause.
[R] ARRAY_VIEW_TYPE_NAMES: schar = {signed char}, uchar = {unsigned char}; no name in two suffixes of different size or sign.

---------------------------------------------------------------------------------------------------
(3) Nothing the encoder writes is refused; nothing older is weakened
---------------------------------------------------------------------------------------------------
[R] 177 real files lint-clean, one sequential process (P/corpus.py): all 56 W/build/m4.6/s6/h/vpr/tests/memory/heap_char_*.vpr, all
    28 heap_array_*.vpr, every W/build/m4.6/s6/il-analyst-h2/st6/hc*.vpr and h1*.vpr; 400 array-family view heads; element types
    present: schar 85 files, uchar 23, int 80, long 3. 14 of them also through the command line, one at a time (P/spot.out).
[R] The other four element types occur in NO file of either corpus (grep), so I emitted them: heap_array_first_slot.c with the
    element `short`, `unsigned short`, `unsigned`, `unsigned long` (copies in P/emit, W/build/cerastes verify --keep-vpr=P/emit/eN.vpr;
    all four verified): all four lint-clean; their tags are `short (2 bytes each)`, `unsigned short (2 bytes each)`, `unsigned int (4
    bytes each)`, `unsigned long (8 bytes each)`, their lower bounds `(-32768)` and bare `0`, as the lint now writes them.
[R] The encoder's empty branch on a literal: 4 lines in all of h/vpr, all `if (t__N == LIT_N()) { }`; heap_char_strcpy_into clean.
[R] A/scripts/test_lint_viper.py ArrayViewRegroupTests ArrayViewTests PartHViewTests: 42 tests OK (21.7 s). The 6 new tests against
    HL's lint_viper.py (a scratch copy, removed): 99 subtests fail for the right reason (52 antecedent, 16 first clause, 4 zero-row
    consequent, 26 reason, 1 SF2 test); 7 more failures of the clean-control test are an artefact of my copy (no internal/decisions
    beside it). The owner's figure is 105; the difference is not determined.
[I] Reading the diff: `_array_view_rows` has one caller (4948) and its new text has the same `norm_viper` image as the old, so the
    older comparison (`atoms != want`) is unchanged; the three new tests in `array_view_problem` only return refusals; the `malloc`
    reason test stands in an `else` after the two older ones; `lit_empty_if_problem` is an `elif` between two refusals (when it does
    not fire the line falls to `lit_search_end_problem` as before). test_lint_viper.py: one fixture helper edited, no assertion
    (note N3). lint_mutate.py: 7 classes added, `CH_CLASSES` keeps its 11 (test_lint_mutate.py:1304 pins it).
Out-of-scope survey (alloc_struct two-binder rows, copy_arr, the one-cell views' first clause): not audited. Nothing in this diff
    makes it worse: `view_problem`, `struct_allocation_problem` and `array_allocation_problem` are not touched, and the one-cell
    path's dispatch in `lint_views` (about 5045-5048) is unchanged [I, from the diff].

---------------------------------------------------------------------------------------------------
ISSUES
---------------------------------------------------------------------------------------------------
Blocking: none.
Should fix:
S1. A/scripts/lint_viper.py:19559 (the dispatch to `lit_empty_if_problem`) with 19200: SF2 is closed only for the canonical spelling.
    The dispatch tests the raw line for `) { }` at its end, so `if (null == LIT_1())  { }` (two spaces before the brace) and
    `if (null == LIT_1()) {}` are ACCEPTED with any identifier [R, P/sf2.py on part_h/emitted_heap_char_strcpy_into.vpr; the
    canonical E1 form and X's E1, E1 (atk2), E11 are refused]. No soundness weight (an empty branch assumes nothing [I], HL's own
    weighting); not a regression (HL's lint took every spelling). Fix: decide on the whitespace-normalized line and send every line
    `lit_body_line_problem` admits as an empty branch to `lit_empty_if_problem`; twins: the two spellings above.
Notes:
N1. 4924: the guard of the second clause is still compared through `norm_viper` alone; 120 parenthesis edits of it, over the 3 files, pass
    the lint. All are ill-typed or unparseable Viper (two forms run, above), so no formula changes; comparing it as written would
    make the lint's answer independent of Silicon's type checker. The counted view's two `requires` (4910) and the globals `requires`
    (4900) are also read through `norm_viper`: untouched by this diff, and their tokens have no second well-typed grouping [I].
N2. The reason's text BEFORE `; typed view:` is not read: `...; typed  view: an array of signed char (1 bytes each); typed view: an
    array of int (4 bytes each), ...` (two spaces in the first) and a lead sentence saying "a block of signed char (1 bytes each),
    every byte zero" are accepted on an `int` view [R, P/tags.out]. The pinned clause is true and the Viper is the encoder's;
    the same holds for the `calloc` and `free` views; older than this diff and outside B2 as HL wrote it.
N3. A/scripts/test_lint_viper.py:21007-21010: `ArrayViewTests.retype`, the fixture generator of two existing tests, was changed so
    they pass (it wrote `(0)` for an unsigned lower bound and left the reason naming `int`). No assertion and no `expect:` line
    changed; the new text is what the emitter writes [R: uchar in the corpus, ushort/uint/ulong in P/emit]. For the owner's
    awareness, since it is an existing test's input that moved.
N4. No test under tests/ gives a counted or whole-block view of `short`, `unsigned short`, `unsigned` or `unsigned long` (0 files
    in h/vpr and st6): the lint's exact text for four of its eight suffixes has no regenerated file behind it. Older than this
    diff; my four emitted files settle today's text, a test each would keep it settled.
N5. The exact comparison refuses 2612 of my equivalent mutants (a redundant pair inside a row): intended; a printer change in a
    view row's grouping fails the lint at once (fail-closed).
N6. Not determined: whether the full check runs the seven `av-*` classes (no script under scripts/*.sh names them or the `ch-*`
    ones); reading check.sh's lint_mutate invocations settles it.

---------------------------------------------------------------------------------------------------
REPRODUCED / NOT RUN
---------------------------------------------------------------------------------------------------
Reproduced [R]: every HL B1 and B2 exhibit refused, controls accepted; E1 (both), E11 refused, E6 accepted (as the owner says);
    the 6 new tests pass and fail against HL's lint; 177 + 4 real files clean.
NOT run: the corpus lints (12074, 4626, 4588 files), the whole test_lint_viper.py (2478), test_lint_mutate.py (83),
    test_viper_tokens.py, lintcmp.py, lint_mutate.py over the `av-*` classes (206 mutants) and its `AvClassTests`: the owner's counts
    for these are not reproduced. Silicon: 2 runs only (the two guard forms) plus the 4 cerastes verify runs; no HL exhibit re-verified.
    Not enumerated: views in a program with globals (the leading `requires`), a schar calloc view, the encoder-text calloc view,
    edits of two pairs at once beyond the hand shapes, the conjuncts between the guard and the first row beyond the first 60
    characters (they fall under the same exact comparison [I]).
Processes: all mine have ended (pgrep empty for my scripts, Silicon, cerastes). I wrote only under P; no file in A is newer than my
    marker; the scratch copy P/old is removed. The `git`/`git-remote-http` processes seen at 18:21 are not mine.
