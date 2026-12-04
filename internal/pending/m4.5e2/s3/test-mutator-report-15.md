# test-mutator report 15 (Task 16)

Edited: tests/memory/ptr_spec_apply_quantified_callee_row.c only.

## Function removed (read, then removed; it was lines 27-39, after the last other function)
```
int in_invariant(void)
{
  int a[1] = {9};
  int m[2][1] = {{1}, {4}};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && mu(a, m[1], 1) == -1)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i++;
  }
  return a[0] + m[0][0];
}
```
(with the blank line before it). The file ends after `in_check`'s closing brace (26 lines, was 39).

## What stayed
`nonneg`, `mu`, and `in_check` with both `check` applications (`mu(a, m[1], 1) == -1`, `mu(a, m[0], 1) == -1`). Every registered row's meaning is unchanged (`expect: verified`, `native-ok`, modes c23 and c++20 untouched). Line numbers: nothing moved in `in_check` (L19-L26) or in any header line, because the removed function was last; no line number appears in a comment or header of this file. The `Pins:` line (L4) was rewritten (line count unchanged): it now says the row is applied in a `check` only, and that the loop-invariant position is NOT pinned here because the Viper lint's application-guard rule (older; the frozen base lint refuses the same lines whatever this session's patches do) refuses the Viper of `mu(a, m[1], 1) == -1` in a loop invariant over a local array, so the full check would fail; the form is the base's, not Part C's, and the lint gap goes to S9's list. L5 (pre-registered comment) is unchanged.

## Twin
negative/ptr_spec_apply_quantified_callee_row_wrong.c holds no invariant (read; it has only `nonneg`, `mu`, `in_check`, error check @ L23). Unchanged.

## Runs (all local, this workstation, TMPDIR=/tmp/claude-1000/s/074123931779/scratchpad, `. build/env.sh`, the worktree's build/cerastes dated Dec 4 07:07; uptime load 6.4 before, 8.7 after)
1. `python3 scripts/run_tests.py -j 2 tests/memory/ptr_spec_apply_quantified_callee_row.c tests/memory/negative/ptr_spec_apply_quantified_callee_row_wrong.c`: 12 passed, 0 failed, 0 skipped (positive c23 and c++20 PASS, native-ok clang and GCC in both modes; twin c23 and c++20 PASS), 24.6 s wall (local time, both files together). Output: build/e2s3-t16-run.txt. No missing-binary failure occurred.
2. `python3 scripts/run_tests.py --check-headers`: 7157 of 7157 headers ok, 0 orphan golden files, 1 skipped.
3. `sh build/m4.5e2/native.sh <positive>`: clang and gcc, c23 and c++20, rc=0 all four.
4. `git status --short tests/ doc/modules/ROOT/examples/`: 157 lines (143 `??`, 10 `D`, 4 `M`). Unchanged by this task apart from the one positive's content.

## Viper copy
build/m4.5e2/lint/vpr-final-4-row (copied with `cp -a build/vpr` right after run 1; the directory did not exist before). Files (9): MANIFEST; tests/memory/ptr_spec_apply_quantified_callee_row.c.{c23,c++20}.vpr and .vpr.map (4 files); tests/memory/negative/ptr_spec_apply_quantified_callee_row_wrong.c.{c23,c++20}.vpr and .vpr.map (4 files; the twin came with the run).

No commit, no other file changed, no background job left.
