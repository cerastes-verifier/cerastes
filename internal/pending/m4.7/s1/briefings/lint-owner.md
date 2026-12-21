# lint-owner, a test-mutator instance (M4.7 session 1): what the lint knows about method stems, field prefixes and enumerations

Read first: `$S/briefings/common.md`. Role `lint-owner`: report `$S/lint-owner-report-1.md`, scratch `$S/lint-owner/`.
**Machine share: 0 verifier runs.** Reading only: you change nothing. Your files in later sessions are
`scripts/lint_viper.py`, `scripts/lint_mutate.py`, `scripts/test_lint_viper.py`, `scripts/viper_tokens/`.

**Why.** Record 0076 (the plan's §2, items 2, 5, 8, 9, 15, 16) adds to the emitted Viper: two method stems per function
type (`fnptr_ext_<k>`, a trusted bodiless method with the tag `// cerastes:trusted-contract`; `fnptr_call_<k>`, an
ordinary verified method whose map entries carry the new category `function-type`); an `Int` value without a range; in
Part C a field prefix `v_fn_<n>_<name>` with its flag `d_fn_…`; in Part N1 a predicate instance over a loaded place with
an atom beside it. The lint must accept exactly these and nothing near them.

Deliver, from the code (start from `internal/pending/m4.7/planning/survey-cells-results-lint.md` section 6 and
`internal/notes/m4.7.md`, and verify every line number; they are for `6e27aaf7`, which this tree equals):
1. Every lint rule, constant and regular expression that names or classifies a **method stem**, with file:line, what it
   does today with an unknown stem such as `fnptr_ext_3` and `fnptr_call_3`, and the change Part A needs (positive
   identification: the exact shape accepted, everything else still refused).
2. The same for every **field prefix or suffix** (`_leaf_kind`, the views, the flags) and for every place that tests
   `enum_`; what an unknown suffix such as `v_fn_1_cb` is classed as today (the planning read: an integer with a standard
   range, which would be wrong silently).
3. `MAP_CATEGORIES` and every copy of the category list a lint or test reads.
4. The predicate rules Part N1 touches (`PRED_ACC_RE`, `PRED_PERM_ROW_RE`, the atom-beside-an-instance rule, the
   liveness rule): what each accepts today, and a first design, with its size and its risk, for an instance whose
   argument is a loaded cell. The plan calls this the estimate's largest risk: say which rule you cannot see how to
   write.
5. Which unit tests and mutation operators (`test_lint_viper.py`, `lint_mutate.py`, the token corpus) pin each of
   these, and which new ones each part needs.
A table per item. One report, then you are done.
