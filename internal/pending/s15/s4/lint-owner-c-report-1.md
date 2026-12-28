# lint-owner-c report 1 (S15 session 4): Part P's lint rules are built; proof 0 reports; both suites green (08:12Z 2026-12-28)

Marks: [R] read or run this session, [I] inferred. Counsel calls: none. No Silicon run. Not run: `check.sh`, `test_run_tests.py`.
Files [R] (sha256): `lint_viper.py` 0877a38d82d8, `lint_mutate.py` e73369e29165, `test_lint_viper.py` 2fa414400853, `test_lint_mutate.py` 1bf508004e26, plus 26 NEW fixtures `scripts/testdata/part_sp/ro_gp_*`, `ro_framed_beside_atom.*` (untracked: `git add` them).
Final files [R]: `test_lint_viper` 3452/3452, `test_lint_mutate` 222/222, "files unchanged" (`lint-owner-c/suites-r2`); `--check-headers` 15719 ok.
Proof [R]: `base/vpr` 18713 clean; `base/st`, the Part P drafts (test-mutator-b, -c), the self-test `const_ptr_init_*` and the tree's `str_result_*`/`forall_const_table*`: only "no MANIFEST" (hand-made directories). Viper from `frozen/p2`.

## Rules (positive identification; all Part P but the block "older" below)
- `program_start`: a read-only block's address is accepted only in a one-cell pointer global's own value row (leaf, element, read-only cell: refused); a store of it into any cell is refused (arrays too).
- Holders: a method with a body that names such a `gp` holds `K`'s group (so RO7 and the group texts apply).
- Designation: `==`/`!=` of `gp`'s cell, or a temporary loaded from it, with `K`'s own first address (`loc(GB_K(), 0)`, array code `loc(block_of(ga_K), offset_of(ga_K) + 0)`), and the one-past-the-end row over that pair; in holders' clauses, their `__wf`, loops and bodies; never in a bodyless or entry contract.
- Lend through `gp` to a holder: a place formed from `gp`'s value (no further load) takes the CALLEE's group terms, by the exact chain; a bare lend amount of it is refused; a range lend needs the row `(C <= 0) || <block of gp's value differs from EVERY callee block>`.
- Smaller: the alias sum row over a pointer read from a global; empty case splits over a loaded value.

## Older than Part P (the base lint refuses them [R]; the draft `const_ptr_init_lend.c` needs them; please have the audit read them)
- `ensures reads(*p) && r == K[0]` over a `const` array: (a) `ro_other_cover` takes `(p == loc(K, c))` and the folded `GB_K()` for `block_of` at a constant index; `ro_drop_other_cover` is also applied to such a line;
  (b) a clause row that names an ARRAY block beside an atom is refused only where an `acc`/`perm`/`old` SUBJECT names the block (was: any such word in the row); every other mention of the block still has to be a framed read. (b) is a loosening of a row rule.

## Two old lint tests changed (record 0078 item 11 (b) allows what they refused)
- `test_a_global_holds_no_address_of_a_scalar_block` is now `test_a_pointer_global_holds_a_scalar_blocks_own_address` (accepted; `K`'s next cell and a member refused). `test_a_global_that_holds_the_address_of_the_structure_is_refused` now expects the pointee-type refusal.

## Mutants
- New classes `ro-gp-value-row`, `-term-dropped`, `-range-row`, `-designation`; over the drafts term and range-row all refused; the existing `ro-*` share, group and return classes: 0 survivors [R].
- Left, the text cannot show it: `program_start`'s value of `gp` pointed at another block that every holder holds too (4, `const_ptr_init_lend_other_block`; the source alone says which); a path condition or an empty split that names another block.
- [I] A range over a member array of `gp`'s object has no range-row demand (the lowering does not identify it: exit 3, fail closed).
