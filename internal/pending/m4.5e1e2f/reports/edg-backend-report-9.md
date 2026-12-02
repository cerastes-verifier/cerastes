# edg-backend report 9: Task 9, encoding.md section 6's witness paragraph after audit round LW; refs/tmp/e1e2f-edg03

No box run. Read item 17's amended text first (record lines of "The type witness": the `pf_` method clause, the perturbation sentence, the loaded-pointer sentence).
## Edits (worktree; the three sentences changed in place, one clause each)
- (a) internal/encoding.md: after "...the witness on function heads is M4.5f1's)": "; a `pure` function's definition check (its `pf_` method) takes none either until then: a witness on its head is refused and its table-reading groups are refused for want of one (fail closed)".
- (b) "...where its group reads a table (measured, by linting the unit again with every structure-typed allocation that states a member's length perturbed, `alloc_struct_`, `alloc_arr_struct_` and `zero_arr_struct_`: question 432; elsewhere the entry is checked for its form)".
- (c) in the combine sentence: "every type a pointer loaded in the group names (a pointer is loaded only where the group uses it as a block root, `member(<term>.v_ptr_struct_T, k)` or `block_of(...)`; a row that only states or compares its value loads nothing)".
- soundness.adoc: read; no contradiction ("only where its group reads a type table (measured by linting the unit again with the allocations perturbed)" and "a Viper `function` gets none" stand); not changed. testing.adoc and the scripts unchanged since edg02.
## refs/tmp/e1e2f-edg03 = b77205c3ac3b86ae312c823fd6f6882e6739d00a (parent 8ae0d0f2, temporary index; the same six files; each blob cmp-equal to the worktree file)
`git diff --stat edg02 edg03`: internal/encoding.md | 6 +++---, 1 file changed, 3 insertions(+), 3 deletions(-). `git diff --stat 8ae0d0f2 edg03`: 6 files changed, 306 insertions(+), 18 deletions(-) (as edg02, the paragraph's length aside). shellcheck on the three scripts: clean.
## Baseline note
Kept, untouched, in lane work: build/e1e2f-j2/regen (7643 programs) and build/e1e2f-j2/vir (3644 cases) and the copies in lane lint; if `git diff j2 j3 -- src tests` is empty they are the new baseline (no regeneration). Lane base still holds the 8ae0d0f2 baseline in build/e1e2f-base/.
