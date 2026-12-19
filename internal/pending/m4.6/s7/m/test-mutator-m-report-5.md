# test-mutator-m report 5 (the viper_mutate.py lane, frozen/m) and the Audit M tests

**Outcome.** The lane ran on the 29 must-fail (`error`) `main_args_*` tests of the first 57 plus `main_args_struct_freed.c`: 317 + 17 mutants, no invalid, `--jobs 4`, ~13 min.
Killed 73 of 317 (+0 of 17). **35 NEW unkilled (class, row shape) groups** in the first set and 6 in `main_args_struct_freed.c`: none closed by a new twin; each is named below
with why it is redundant (below). Only one optional twin is proposed (see Honest limits). Nothing was changed to make a survivor disappear.
Files (all under `$S/test-mutator-m/`): `mut.jsonl` (346 results incl. 29 bases), `owed.md` (the tool's owed table), `mut2.jsonl`, `owed2.md` (struct_freed), `base_err/` (Silicon on each unmutated Viper), `vpr/`, `vpr2/`.

## How the survivors split [R: script over mut.jsonl and base_err/]
244 survivors of the first 317: **25 are rows that FAIL in the base** (a sibling row at the same C line and category also fails: dropping one changes nothing: merged errors, as `str_strlen_read_past.c`
registers one `permission` for several rows) and **219 are rows that PASS in the base** (the same statement's other rows: a must-fail twin only exercises the row that fails; dropping a passing row
cannot change a verdict; the tool counts it as "no twin exercises it" because it mutates every check row at the C line of an expected error: `--rows expected`).

## The 35 new unkilled groups, by family
| # | family (tests) | disposition |
|---|---|---|
| 5 | cell flag / permission / bound rows of an `argv[k]` load at a PASSING load (`d_ptr_schar`, `perm(v_ptr_schar) > none`, the bound row of index 0 or 1), in cmp_argv1, main_args_global_reload_other.. | redundant: for `k <= argc` the rows hold by `program_start` (the share and the flags are given), they cannot fail; the same rows FAIL for `argv[argc + 1]` (`main_args_end_read_past.c`, `main_args_step_unguarded.c`), where `out-of-bounds`, `permission` and the flag row merge into the registered pair (one of them, `d_ptr_schar` of `+ (argc + 1)`, survives as a merged sibling, see end_read_past in owed.md). Only a mutation of `program_start`'s own rows reaches them (a trusted method: the edg-backend-base mutation/lint lane's). |
| 10 | rows of `argv[argc]` read inside a `check` under the check's own premise (`count == argc ==> ...`) in nullptr_wrong | redundant: same as above (index `argc` is in the share, the rows pass); the check fails on the `!=` itself, not on a row. |
| 2 | the `ARGV_LIVE` use row at a passing load of `p + 1` (cmp_plus_one, offset_one) | redundant: the row holds there by the block of `argv[0]` (offset_one: the pointer `argv[0] + 1` is formed and the failing row is the place row); the same row SHAPE fails in `use_freed.c` / `use_after_scope.c` / `struct_freed.c` where it is killed (those groups are not in the owed list). |
| 10 | the quantified rows of the call to a callee that needs `owns_range(char **, n)` (pass_owns_range) and `pass(argv, argc + 1)` (pass_plus_one): `acc(v_ptr_schar)`, `acc(d_ptr_schar)`, value row, `none < t`, `t < write`, the use row of `argv`, `0 <= n` | redundant by merging: in pass_owns_range every one of the quantified `acc` rows FAILS (main holds a read share), all reported as one `permission` at the call; dropping one leaves the others. In pass_plus_one they pass and only `argc + 1` overflows. The same rows exist for `int` elements in the `range_call_*` twins; only the cell type (`ptr_schar`) is new. A per-row twin would need a caller that holds exactly all-but-one cell field of a range: not constructible from C. |
| 6 | the load rows of the global `saved` (`!= null`, `perm(v_ptr_schar)`, `d_ptr_schar`, `>= amt_0`, the WF row) in global_reload_other | redundant: ordinary global-load rows with a `char *` cell; they hold (main's `reads(saved)` is in the contract), the failing row is the use row (killed). Twin only for the cell type: a function without `reads(saved)` reading a `char *` global: exists for `int` (`global_*` tests). |
| 1 | `invariant` row, `bound-widened` (count_invariant_entry) | redundant: the invariant fails on its `count >= 1` conjunct, so widening another conjunct's bound leaves the same error; `count_invariant_preserved.c` fails on `i <= 1` and `invariant_weak` on the missing conjunct: the three twins cover the three conjunct shapes of this invariant. |
| 1 | `exhale` of a block-scope local at its scope's end (cmp_local) | redundant: after the failing comparison the exhale is the scope-exit of a local whose address is only compared; the scope-exit exhale family has its twins (`array_*_keep`, `lifetime_*_after_block`) for other shapes. |
`struct_freed.c` (6 new groups, all unkilled): the two use rows of the structure copy (V122 the leaf's use row `(t != null) ==> (lv>none || ARGV_LIVE)`, V127 the copy's) BOTH fail on the freed pointer
and merge into the one `lifetime`; dropping either leaves the other: redundant by merging, and the disjunct's second site is killed as a whole by this twin (weakening it, the mutation the lane does not model, would make
the twin verify). Its 4 `exhale` survivors are the scope-exit exhales after the failing copy.

## Honest limits
- The lane's `assert-dropped` mutation can never kill a row that always holds; the disjunct itself (the weakening) is what the twins `use_freed`, `use_after_scope`, `struct_freed`, `pass_load`, `global_reload_other` test, and they pass against the real encoder. A mutation "ARGV_LIVE disjunct on every use row" is the Audit/lint's rather than this lane's.
- I did not add twins to chase individual survivors; the families above are the ones I would add on request: (1) a `char *` global read without `reads(saved)`; (2) `owns_range(char **)` split by cell field is not constructible. Say if you want (1).

## The Audit M tests (should-fix 3 and 1) [R: run on frozen/m]
- tests/memory/main_args_struct_reload.c (verified, both modes, native-ok, from the auditor's q3_j.c without its trailing `check(false)`): PASS.
- tests/memory/negative/main_args_struct_freed.c (`lifetime` at the structure copy, q3_e.c): PASS.
- tests/memory/negative/main_args_reject_decreases.c: registered `rejected cerastes-contract_on_main @ L9` (a GUESS); on frozen/m it FAILS as expected: `unsupported_expression @ L9` (the backstop's false text: the very defect should-fix 1 names). To be run on frozen/m2; correct the tag then with its reason (question 160). Likewise `main_args_reject_marker.c` (its text changes, not tag or line).
Totals now: 61 `main_args_*` tests (14 positives incl. struct_reload; 47 negative) + 3 fixtures; 60 pass on frozen/m, `reject_decreases` waits for m2. `--check-headers` on all 64 files: ok [R]. No process left running.
