# mutator-carriers report 1 (M4.5e3 session 4): Commit 5's five limits

W = the worktree m4.5e3; S = W/build/m4.5e3/s4; O = S/mutator-carriers. Table and method: **S/carriers-f3.md**. `counsel` calls: 0. No permission denied. No commit, no file of W changed.

## 1. BLOCKS COMMIT 5's check (not mine; lint-owner's file): the Viper lint refuses two of the new tests
`python3 scripts/lint_viper.py` on the frozen-f3 Viper of `tests/memory/forall_global_contract_forms.c` and `negative/forall_global_contract_forms_wrong.c` gives 3 problems, all
"the marker of lemma `weaken`/`strengthen`/`positive` stands right above `method f_<name>__<id>(<formals>)` ...". The lemmas take no parameter and `reads(g)`, so the head is `(amt_0: Perm)` alone, and
`LEMMA_HEAD_RE` (W's `scripts/lint_viper.py` ~25457, the same text at HEAD) admits amounts only after a formal. An older false refusal that no corpus file had; `check.sh` lints build/vpr, which holds both.
Fix for the owner of the file: allow `amt_..` alone in the formals group, with a test (reproducer: O/drafts/lemma0.c). The other 11 F3 files linted clean.

## 2. Carriers
All five limits have a must-fail that turns red. From the tree: limit 1 (`facts_wrong` L47, L63), 2 scalar (`wrong` L69), 3 return row (`wrong` L61), 5 (`struct_wrong` L77).
**Without a tree test, drafts to land** (O/drafts/, headers written, one row each, both modes through the driver with frozen f3):
| draft | limit | row |
|---|---|---|
| forall_global_contract_struct_past_wrong.c | 2, a leaf class of a global array of structures | permission @ L21 |
| forall_global_contract_formal_wrong.c | 4 | permission @ L18 |
| forall_global_contract_chain_wrong.c | 3, a call row | precondition @ L30 |
| forall_global_contract_conv_wrong.c | 3, a function-pointer conversion row | function-type:precondition @ L30 |
Landing them: tests/memory/negative/ and the count pins of scripts/test_run_tests.py (not done by me).

## 3. For record 0082 item 11
- Limit 3 cannot verify a wrong program: a Silicon check of its own stands behind each call, return and conversion row (the error becomes `internal`). The bare read in place of the chain changes no row.
- Limit 4 is narrower than written: of the wider disjuncts only "bounds dropped (the block test alone)" passes the lint and loses a row; `< 5` and `true` are refused. Its carrier needs `p` tied to `g` through a
  `pure` function whose `ensures` says `r == (a == b)` (`p == g` and `p == &g[0]` are refused in a contract).
- Limits 1, 2, 5: the forms the lint refuses are in the table (they are no limits).

## Not run
The self-test `fqg_two_globals*` plants; a `run_tests.py` run over the drafts (the driver was run per file and mode); `viper_mutate.py`.
