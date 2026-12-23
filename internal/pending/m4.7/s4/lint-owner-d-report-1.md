# lint-owner-d report 1 (M4.7 session 4): Audit S1's F1 and F2 in the lint

## Outcome
F1 and F2 are fixed in `$S/s1-wt/scripts`, which now holds the whole lint of the last commit. Nothing entered `$W`; no Silicon, no build. All 23,623 files of `base1/vpr`, `base1/st` and `st-s1` lint clean [R].
The 53 staged string programs (90 files) and the 28 of `grants/` (32 files) lint clean [R]. **`pred/` (92 files) does not: 16 problems in 10 files**, from a third refusal that the merge base already has and that has nothing to do with
function pointers (below). A separate patch fixes it; with it `pred/` is clean.

## Decision needed
**Apply `f3-getter-null.patch`?** I did not put it into `s1-wt`: the briefing names F1 and F2 alone.
- **Fact [R]:** a call whose instance argument is written `NULL` under a getter clause (`push(NULL)` with `nodes(head) && count(head) < INT_MAX`) is refused by the lint. The merge base's binary and lint refuse the same program without any
  function pointer (`lint-owner-d/o/plain_pred_null.c`: 2 problems). Fail-closed; the Viper is rows only (`assert perm(P_nodes__1(null)) > none`, `assert true && (((null == null) ? pg_count__0(null) : 0) < ...)`).
- **Consequence:** I infer that `check.sh` cannot be green with `fnptr_pred_callbacks*` in the tree (it lints the tests' Viper).
- **The patch:** in a call's `assert` row alone, the guard `null == null` over an argument written `null`, and the framing row `perm(P(null)) > none`. Its unit (`GetterNullArgumentTests`, fixture
  `testdata/predicates/emitted_getter_null_argument.vpr[.map]`, in `lint-owner-d/`) and the nine getter classes: 115 OK [R].
- **Recommendation:** apply it with the predicate commit.

## Merge step [R]
- lint-owner-c's addendum was already in `s1` (`diff s1-wt sidestr` is 722's lines only).
- lint-owner-b's report 2 was not: applied `lint-owner-b/r2/b722-on-sidestr.diff` (offsets only) and copied `q76_cells/main_*` (10 files).

## F1: what may stand between the binding of a ghost length and its call (`_string_call_problem`)
As before: `assert` lines, `t__k :=` of another temporary, another call's line. New, both exact:
1. `if (A == B) { }` on one line: one `==` outside parentheses, no other space outside parentheses in `A` or `B` (`_is_case_split`). `lower.cpp` writes it in `call_atoms` (liveness cells of two atoms, cells against the caller's `reads`
   places and the loops') and in `result_splits` after a call that returns a pointer.
2. `if (G) {`, then only `assert` lines one level deeper (at least one), then `}` (`_assert_block_start`): the marked rows of a guarded range. The block is passed over whole, so **no row inside it counts** as one of the string's rows.
- **Fold lines cannot stand there:** the encoder refuses a call with a predicate instance that is not a statement of its own [R: probe].
- **Still refused, not probed to occur:** a write or an `if` of a conditionally evaluated operand, and another call's `b__N :=` binding, placed there. `i++` and `c ? i++ : 2` as arguments put nothing there [R]. Fail-closed.
- It was far wider than the audit said: 12 of my plain-call programs were refused by the merge base's lint (two reads or owns cells, a global, a guarded cell or range, a loop, a call after a pointer result), and all are clean now [R].

## F2: the use row of a computed pointer (`ro_mask_computed_use`)
- `X` is `loc(block_of(B), offset_of(B) + I)`, the same with `- I`, or `loc(member(R, K), I)`; `B`, `R` are a name, `LIT_k()`, a global's slot `loc(GB_g(), N)` or such a term again; `I` is one balanced term (`ro_computed_pointer`).
- The disjunct is read only in the whole row `assert [PC ==>] (X != null) ==> <live>`, `<live>` being the lowering's text built from that `X` (plain, store form, with or without `ARGV_LIVE`; `use_live_forms`, which `argv_live_forms` now calls).
- Sound: the disjunct holds only if `X` lies in a global's block, which never ends; it stands in an `assert`; it is over the row's own pointer.
- The merge base refuses these too (`q/offs.c`, `q/index.c`, `q/more.c`, plain calls) [R].
- The global-slot form is tested on the functions only: a structure global beside a `const` array is refused for another reason (below).
- **Noticed, not changed** [R: code]: the old reading over a *name* (`RO_LVLOC_DISJUNCT_RE`) replaces the disjunct wherever it stands in an `assert`, without tying the name to the row's pointer. Looser than the new one.

## Tests and mutants [R]
- `test_lint_viper.py`: `StringCallWindowTests` (5), `ReadOnlyComputedUseTests` (4). The touched classes (25) 376 OK; after one twin added later, `ReadOnlyComputedUseTests` 4 OK.
- `test_lint_mutate.py`: `WindowClassTests` (2); ten classes, 66 OK.
- `lint_mutate.py`, new set `WINDOW_CLASSES`, over the five new fixtures: `str-window-line` 19, `str-row-guarded` 12, `ro-use-row` 75; 0 clean.
- Ablations (`lint-owner-d/ablate.py`, `ablate.log`): 14 conditions removed one at a time; each makes a test fail. One (`use: any pointer`) survived the first run; I added the twin that kills it.
- Not run: the whole lint suites, `test_viper_tokens.py`, `check.sh`, `run_tests.py`.

## Files
- `lint-owner-d/lint-d.patch`: the four files against `refs/tmp/m4.7-s4-s1` (it includes lint-owner-b's report 2). It does not apply to `$W` as it stands, which lacks 722 and the strings.
- New fixtures, **not in the patch**, `.vpr` and `.vpr.map` under `s1-wt/scripts/testdata/`: `part_s/emitted_str_reads_place` (audit `l07`), `part_s/emitted_str_splits`, `q76_fnptr/str_reads` (audit `l01`),
  `part_c2/emitted_ro_offset` (audit `p02`), `part_c2/emitted_ro_computed`; and `q76_cells/main_*` (already in `$W`).
- `lint-owner-d/f3-getter-null.patch`: applies on top of `lint-d.patch` [R].

## Other refusals of the merge base's lint met while probing (not built; all fail-closed; for you to file)
Each is correct encoder output that the lint refuses, with no function pointer [R: base1 binary and lint]:
1. A structure global beside a `const char` array, two declarations and one reader: "the global facts row ... says `len(GB_NAME__0()) == ?`" (`o/struct_global_beside_const.c`).
2. `main(argc, argv)` that reads `argv[0]` in a unit with a `const` array: the case split `if (t__0 == loc(GB_NAME__0(), 0)) { }` is refused (`o/argv_const.c`).
3. A string literal argument in a function that holds `owns(*h)` of a structure with an array member: the literal's return rows (`o/literal_member_return.c`).
4. `forall` rows over a structure that has a pointer member to itself beside array members (`q/members.c`, lines 176, 245, 558 of its Viper).
The first two are small programs a user could well write. Paths are under `lint-owner-d/`.

No process of mine is left.
