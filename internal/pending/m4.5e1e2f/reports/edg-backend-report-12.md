# edg-backend report 12: Task 12, encoding.md section 6's witness paragraph after the 00:45 UTC amendment of record 0064 item 17; refs/tmp/e1e2f-edg04

No box run; text only. Read: the state file, the end of report 9, record 0064 item 17 ("The type witness", "What it does not do"), encoding.md section 6's paragraph, soundness.adoc's struct-types bullet.

## Edits (internal/encoding.md, the one paragraph; the previous copy is build/m4.5e1e2f/encoding.md.pre12)
- (a) The combine sentence now reads: a witnessed group is cleared when the run of the variant that holds its root entry's type finds no problem on any line of the group (question 433); the loaded-type clause and "no single table's run holds them all" are withdrawn (audit rounds LW and LW2); a group whose entry's type has no allocation reads no table and is cleared as before. The parenthesis on loaded pointers is gone.
- (b) The dropped-entry sentence gained "except in a unit whose row or matrix allocation of scalars, `alloc_arr_row_` or `alloc_arr_mat_`, states a length at the same member key: that count is pinned from a method the perturbation does not move, so the group reads no table and a dropped entry with the rows restated at another type's count lints clean, as it did before Part W; question 440, open for the owner".
- (c) The paragraph did name `zero_arr_struct_` (as one of the allocations that state a length); now: "every trusted allocation of a structure type perturbed: `alloc_struct_` and `alloc_arr_struct_`, which state a member's length, and `zero_arr_struct_`, which is perturbed too and states none".
- (d) The sentence that points at the record's "What it does not do" now names, among the admissions, a structure global's group in `program_start` restated consistently at another count, compared with no table (question 439, open for the owner).
- pf_ wording: replaced "takes none either until then: a witness on its head is refused ..." by: the `pf_` method "is the one place the lowering's `wf_method` would write one, but no C program reaches a `pure` function with a structure-pointer formal, so none is written; until then the lint refuses a witness on a `pf_` head and refuses its table-reading groups for want of one (fail closed)".
- Nothing else in the file changed (diff of the file against the pre-edit copy: those five hunks only).
- doc/modules/ROOT/pages/dev/soundness.adoc: read, not changed. Its bullet ("only where its group reads a type table (measured by linting the unit again with the allocations perturbed)", "a Viper `function` gets none", "a missing entry ... refused") is general and does not contradict (a) to (d); (b) is a narrow exception to a missing entry being refused, spelled out in encoding.md and the record; no soundness.adoc change.

## refs/tmp/e1e2f-edg04 = c18de757152b73f54914f092569fb62c7dc48430
Parent 8ae0d0f2, made with a temporary index (build/m4.5e1e2f/edg04.index, removed; the worktree's index untouched: `git diff --cached` empty). Same six files as edg03 (scripts/box_lane.sh, scripts/bootstrap.sh, scripts/check.sh, internal/encoding.md, doc/modules/ROOT/pages/dev/soundness.adoc, doc/modules/ROOT/pages/dev/testing.adoc), each blob checked with `git show refs/tmp/e1e2f-edg04:<file> | cmp - <file>`: all six equal to the worktree.
- `git diff --stat refs/tmp/e1e2f-edg03 refs/tmp/e1e2f-edg04`: internal/encoding.md | 8 ++++----, 1 file changed, 4 insertions(+), 4 deletions(-)
- `git diff --stat 8ae0d0f2 refs/tmp/e1e2f-edg04`: 6 files changed, 306 insertions(+), 18 deletions(-) (the same totals as edg03; the paragraph's length aside).

Not run: shellcheck (scripts unchanged since edg03), format, build_docs (text change inside a paragraph of internal/encoding.md, which the docs build does not include).
