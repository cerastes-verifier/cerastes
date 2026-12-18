Re-read HL (M4.6 session 6): the lint after lint-owner-c4's phase 2 (Part H's rows, the goto pin, CL4's SF1 to SF3, two gap fixes)
Snapshot: build/m4.6/s6/audit-hl-wt (82047346). Previous: build/m4.6/s6/audit-cl4-wt (8c966340).
Time box: 16:30 to 16:48 EST (18 of 30 minutes). [R] = I ran it and read the output; [I] = inferred from code or by argument.

VERDICT: BLOCKING. Blocking list: B1 (a regrouped zero row / range row of a counted character view is lint-clean and makes the
view's `ensures` false: a false assertion then verifies). B2 is blocking only by the letter of criterion (1)'s last named shape
(tag text alone); it is your call, see its last line.

Paths: W = /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6, A = W/build/m4.6/s6/audit-hl-wt,
X = /tmp/claude-1000/s/148884288000/scratchpad/hl (exhibits X/atk, X/atk2, X/atk3, X/atk4, each with its .vpr.map; builders
X/build.py, build2.py, build3.py, build4.py; runner X/run.sh; outputs X/run1.out to run4.out).
Lint, every file, one at a time, both snapshots: cd <snapshot> && PYTHONDONTWRITEBYTECODE=1 CERASTES_JOBS=1 python3 scripts/lint_viper.py <absolute file>
Silicon: $CERASTES_JAVA -Xss128m -jar $SILICON_JAR --z3Exe $Z3_EXE --numberOfErrorsToReport 0 --numberOfParallelVerifiers 1 <file>, under timeout 240.

---------------------------------------------------------------------------------------------------
BLOCKING
---------------------------------------------------------------------------------------------------
B1. scripts/lint_viper.py:4914, 4941-4942 (array_view_problem), with norm_viper (1347) and the new zero row (4940).
    The rows of a counted view are compared conjunct by conjunct through norm_viper, which drops every grouping parenthesis,
    and a quantifier is one opaque conjunct to _flatten_and. So a quantified row whose body keeps the encoder's tokens in order
    and moves its parentheses compares equal. Moving the lower bound out of the antecedent,
        encoder:  forall k: Int :: { loc(block_of(res), k) } ((0 <= k) && (k < p_n__0)) ==> (C.d_T && (C.v_T == 0))
        edited:   forall k: Int :: { loc(block_of(res), k) } ((0 <= k) && ((k < p_n__0) ==> (C.d_T && (C.v_T == 0))))
    states `0 <= k` for every k: the view's `ensures` is false whenever `res != null` (the view's own `loc(block_of(res), (-1))`
    instantiates it). One-line edit of the view; nothing else changed.
    [R] X/atk4/V1r_regeneration_heap_char_calloc_reads_zero_c_c++20_zero_row_regrouped.vpr, from the real regenerated file
        W/build/m4.6/s6/h/vpr/tests/memory/heap_char_calloc_reads_zero.c.c++20.vpr (line 273 edited): lint ACCEPTS, Silicon verifies.
    [R] X/atk4/V1rx_same_and_body_asserts_the_element_read_is_1.vpr (V1r, and line 104 `assert v_v__3 == 0` made `== 1`): lint
        ACCEPTS, Silicon "finished verification successfully". The twin on the unedited view,
        X/atk4/C1rx_control_and_body_asserts_the_element_read_is_1.vpr: lint accepts (a user's check), Silicon REFUSES
        ("Assertion v_v__3 == 1 might not hold", line 104). So the only thing that makes the false assertion verify is the regrouped row.
    [R] The same on the fixture scripts/testdata/part_h/emitted_st_hc_calloc_uchar_zero_read.vpr: X/atk3/V1_* (lint accepts, Silicon
        verifies), X/atk3/V1x_* (`.v_uchar == 1` of a fresh calloc block: lint accepts, Silicon verifies), X/atk3/C1x_* (control: Silicon refuses).
    [R] The range row of a character view, same regrouping: X/atk3/V3_* (calloc, uchar) and X/atk4/V3m_* (malloc, uchar; from
        emitted_st_hc_malloc_uchar_roundtrip.vpr): lint ACCEPTS; X/atk4/V3mx_* (V3m and `.v_uchar == 9` made `== 8`): lint ACCEPTS,
        Silicon verifies. A malloc view of characters is therefore open too, not only the zero row.
    [R] Two more regroupings the lint accepts: X/atk3/V2_* (`((G ==> C.d_uchar) && (C.v_uchar == 0))`: the value 0 for every k,
        outside the range guard: lint ACCEPTS; Silicon refuses it, "Contract might not be well-formed ... insufficient permission") and
        X/atk3/V2b_* (`((C.d_uchar && C.v_uchar) == 0)`: lint ACCEPTS; ill-typed, not run).
    Criteria met: (1) a zero row wider than the encoder's (it implies everything), and (2) a fact the encoder never writes about a
    character block. Not a regression in the strict sense for the wider elements: the SAME hole is in H1's counted view, which the
    CL4 lint has too. [R] X/atk3/V3i_* (scripts/testdata/heap_views/array_rows.vpr, the `int` malloc view's range row regrouped) and
    X/atk4/V3ix_* (and `.v_int == 9` made `== 8`): BOTH lints accept, Silicon verifies; control X/atk4/C3ix_*: Silicon refuses.
    That one is outside this diff and outside criterion (3); it is the same line of code and the same fix.
    The lint-owner's twins do not cover it: `PartHViewTests` edits bounds, value, flag, trigger, binder, position; none moves a
    parenthesis [I, from report 2 section 2]. The lint already has the rule elsewhere
    (test_lint_viper.py:14725 `test_a_regrouped_clause_of_a_trusted_allocation_or_zero_fill_is_refused`).
    Fix: in array_view_problem, compare each quantified row with the emitter's own grouping (whitespace aside), or split each row
    at its one top-level `==>` (one_top_implication, 1797) and compare the antecedent's two conjuncts and the consequent
    separately; the same for the `m = re.fullmatch(...)` at 4921, which reads the first row from the normalized text. Twins: V1r,
    V1, V2, V2b, V3, V3m, V3i; a `ch-zero-regrouped` class in lint_mutate.py.

B2. scripts/lint_viper.py:4947-4959: the reason of a counted `malloc` view is not read at all (only the substring `every element
    zero` is refused); the `calloc` and `free` views' reasons are tied to the rows' suffix.
    [R] X/atk2/T5c_encoder_malloc_int_rows_under_signed_char_1_byte_tag.vpr, from scripts/testdata/part_h/emitted_heap_char_borrow_range.vpr
        (`schar` -> `int` with its range, the free tag `int`; the malloc tag left as `typed view: an array of signed char (1 bytes
        each), a count n of them, decisions 0047 and 0065 item 16, record 0075 item 16`): lint ACCEPTS, Silicon verifies (5.3 s).
        T5b (`short`), T5 (self-test text, `ushort` under `unsigned char`), X/atk/T1, T1b (array_rows.vpr with the tag alone edited): lint ACCEPTS.
    [R] Within Part H's own rows: X/atk2/T6_* (`schar` rows under `an array of unsigned char (1 bytes each)`), X/atk/T2b_* (the
        self-test text, swapped), X/atk2/T6b_* (`typed view: an array of long (8 bytes each), all of them zero`): lint ACCEPTS
        (the calloc twin T2 and the free twins T3, T3b are refused). `ch-tag-type-swapped` generates on `calloc` tags only
        (lint_mutate.py:178), so "0 clean mutants" does not cover this.
    Weight: T5/T5b/T5c are the shape criterion (1) names ("a counted view of a non-character element under a character name"), and
    the CL4 lint accepts the same three files (it never read this tag), so it is no regression. The Viper of T5c is what the
    encoder writes for an `int` block of n elements; the lie is the tag, the only place that says "1 bytes each". If you read
    criterion (1) as needing rows the encoder would not write for that element, B2 is a should-fix; as written, it is met.
    Fix: for `malloc`, the same tail test as `calloc` (4953-4957): one `typed view:` clause, ending in the encoder's
    `an array of <T> (<size> bytes each), a count n of them, decisions 0047 and 0065 item 16[, record 0075 item 16]` or the
    self-test's ``an array of `<T>` of n elements, record 0065 item 16``, `<T>` in ARRAY_VIEW_TYPE_NAMES[suffix] (the regeneration
    also writes `long long (8 bytes each)`: check that name is in the table).

---------------------------------------------------------------------------------------------------
THE ATTACKS, BY CRITERION (all [R] unless said; "refused" = the snapshot's lint refuses)
---------------------------------------------------------------------------------------------------
(1) more slots / a wider zero row. On emitted_st_hc_calloc_uchar_zero_read.vpr unless said (X/atk):
  refused: Z3 `k <= p_n__0`; Z3b `k < p_n__0 + 1`; Z3c from -1; Z3d no upper bound; Z4 the zero row as an `ensures` of its own;
  Z4b joined outside the implication; Z4c before it; Z4d on the first `ensures`; Z4e antecedent `!(res == null) || true`;
  Z4f `(block) || true`; Z4g twice; Z1, Z2 the regroupings WITHOUT an outer pair of parentheses (a top-level `&&` splits them);
  Z2b no grouping at all; Z5, Z5b (calloc's tag tail), Z5c the zero row in a malloc view; Z5d the calloc view named
  `f_malloc__0`; Z5e its tag saying malloc; Z6, Z6b, Z6c a calloc view of `int` with and without the zero row, under a character
  tag ("only a character type has the zero row"); T2 the calloc tag naming the other character type; T3, T3b the free tag
  naming `int`, `char`; T4 range to 65535; T4b `len == p_n__0 + 1`; T4c permission rows over `k <= p_n__0`; T4d `requires 0 <= p_n__0` dropped.
  ACCEPTED: V1, V1x, V1r, V1rx, V2, V2b, V3, V3m, V3mx (B1); T5, T5b, T5c, T1, T1b, T2b, T6, T6b (B2).
(2) a fact the encoder never writes about a character block: B1's files; nothing else found. X/atk3/V5_* (the first `ensures`
  regrouped to `((res == null) || (res == loc(...))) && ((0 <= offset_of(res)) && (offset_of(res) <= len(block_of(res))))`, so the
  offset facts hold of a null result too): lint ACCEPTS, Silicon verifies; pre-existing (V5i on the int view: both lints accept),
  same root as B1 (4908), same fix. I found no use of it; it is listed under SF1.
(3) regression against the CL4 lint.
  The 121 exhibits of CL3 and CL4 (scratchpad/atk, scratchpad/cl4/atk), both lints: 98 refused by both, 19 accepted by both,
  4 accepted by CL4 and refused now (A12, R4b: the goto pin; S1a: SF2; S3a: SF3), 0 refused by CL4 and accepted now (X/run3.out).
  A6, A6b, A6c, A6d stay refused (SF1's own message not isolated: the base rule fires too).
  My 77 files: every "CL4 refuses, HL accepts" is a control, B1, B2 (T2b, T6, T6b: a character suffix CL4 does not know), or:
  the empty `if`. Accepted now: X/atk2/E1_* (`if (v_buf__1 == LIT_1()) { }`, `if (null == LIT_1()) { }`: any identifier),
  E11 (twice). Refused: E10 reversed operands, E4 `!=`, E7 `&& false`, E5 a statement inside, E2b/E2/E2c/E2d an `else` on the
  line or the next (record 0067 item 17's line rules), E3 an undeclared literal (the holder rule), E8 `inhale`, E9 `assert`.
  An empty branch on a ground comparison assumes nothing [I]; `if (t__9 == null) { }` and `if (t__9 == v_buf__1) { }` were
  already accepted (E6; the fixture's own line 306). No criterion met.
  array_view_suffixes [I, by reading 14568-14585 and 20446, 20470]: its set feeds only whole_block_row_problem and the loop-place
  rows (asserts and invariants, 15486-15528); lint_views still pins every view with lint_globals' answer and the facts, so the
  change can add a suffix only for a view lint_views accepts as well. Not attacked with a file: a unit with `GB_` declarations
  and no `program_start` (I expect lint_globals to refuse it; one hand-written file settles it).
  SF2's taint is read only by the store refusal (20031); the goto pin, SF1 and SF3 add refusals only [I, by reading the diff].

---------------------------------------------------------------------------------------------------
SHOULD FIX
---------------------------------------------------------------------------------------------------
SF1. The pre-existing side of B1: H1's counted views of the six wider elements and the first `ensures` (4908) take any
     regrouping (V3i, V3ix, V5i: both lints accept; V3ix verifies a false assertion). Outside this diff; fix with B1.
SF2. The empty-`if` rule (19183) takes any identifier and any number of copies; the lowering writes a temporary, once, after a
     call. Pin it to `t__<n>` if you want positive identification; no soundness weight.
SF3. The mutation classes: `ch-tag-type-swapped` and a tag-tail class for `malloc` (B2), a regrouping class (B1).

---------------------------------------------------------------------------------------------------
REPRODUCED / NOT REPRODUCED
---------------------------------------------------------------------------------------------------
Reproduced [R]: 22 real files lint-clean, one lint each (14 of the 56 W/build/m4.6/s6/h/vpr/tests/memory/heap_char_*.vpr, every
4th; 8 of the 36 W/build/m4.6/s6/h/st/hc*.vpr, every 5th); the 5 fixtures used as controls clean; W's working-tree
lint_viper.py and lint_mutate.py are byte-identical to the snapshot's (git diff refs/tmp/m4.6-s6-hl empty); the four CL4 items
closed (above); the owner's refusals for the zero row dropped/widened/outside/in malloc, a calloc view of int, the tag and free names.
NOT run: the corpus lints (12074 and 4626 files), test_lint_viper.py (2472), test_lint_mutate.py (79), test_viper_tokens.py,
lintcmp.py, lint_mutate.py over part_h and part_c2, mutcheck_h.py: the owner's counts are not reproduced. The 4 self-test files
the owner reports as not linting (h1a_check_*, hcmix_one_and_n*) were not in my sample and not looked at. Not attacked: the
string search's end over a counted block (open point 4), the regrouping of the permission rows (4921; [I] same hole, Viper may
refuse the shape), the whole-block `free` view's rows regrouped (a `requires`: an obligation, not an assumption), `--strict-init`.
Not determined: whether B1's hole is in other rules that compare through norm_viper (view_problem's one-cell views among them);
one regrouped `==>` row per rule through the lint settles each.
Processes: every lint and Silicon run of mine has ended (pgrep empty). All my files are under X; I wrote nothing into the
repository or the CL4 worktree (no __pycache__ there after the same ~200 lints).
NOTE, the snapshot is no longer pristine: A/scripts/__pycache__/run_tests.cpython-314.pyc and
A/scripts/viper_tokens/__pycache__/token_check.cpython-314.pyc appeared at 16:33:04 EST, inside my time box. Every lint of mine
set PYTHONDONTWRITEBYTECODE=1 (lint_viper.py starts no subprocess), my lint before that moment ran at 16:31:59 and my next
command at 16:33:08 ran no Python, so I do not believe they are mine, but I cannot name the process that wrote them. I left
them (read-only brief). They are untracked bytecode, not sources; remove them with the worktree.
