# il-analyst report 2: Part A step 1, the lowering (16:44 to 16:57Z)

**Done and proved: exactly V-1's 113 programs and the 37 listed self-test cases change, each inverse is its base text, nothing refused. No finding.**
**`build/s12/s1/il-analyst/regen1/` is complete** (13,086 `.vpr` with their maps and MANIFEST): the lint-owner can read it.

## The change [R: `git diff --stat`]
`src/vir/lower.cpp` only, 25 lines added, 4 removed:
- `struct Fn`: `std::vector<std::vector<low::LStmt>> landings;`
- `ret()`: `const size_t after_value {out.size()};` after the value; at the end `loop_stack_.empty()` writes `goto l_end` as before (through `jump()`),
  else moves `[after_value, end)` into `fn_.landings` and writes `goto l_ret__<k>`.
- epilogue: if there are landings, `goto l_end`, then per landing `label l_ret__<k>`, its rows, `goto l_end`; then `label l_end` and the leak rows.
The carry triggers, `leave_to` and the two cut edges of the record (`call()`, `result_splits` behind `track_mem()`) are not touched; nothing in the
code contradicts them.

## Proof
- Build: `cmake --build build/cmake` rc=0, 0 warnings (`-Werror` in the compile commands). `scripts/format.sh --check`: 146 files conform.
- Self-test (`S/il-analyst/bin/cerastes-vir-selftest` into `st1/`): 4890 lowering cases, 1418 rejection cases, **0 problems**.
- `unland.py S/base/st S/il-analyst/st1 --list S/v-selftest.txt`: rc 0, "identical 9706; proved by inversion 37; refused 0; listed and not proved 0".
- `unland.py S/base/vpr S/il-analyst/regen1 --list S/v-list.txt`: rc 0, "base 26173 files, new 26173; identical 25947; proved by inversion 113;
  refused 0; statements listed before a jump 0; listed and not proved 0". The changed lists equal `v-list.txt` and `v-selftest.txt` (`diff`, empty).
  Logs `S/il-analyst/unland-st.log`, `unland-vpr.log`.

## How regen1 was made (one deviation)
From `S/base-wt` with `scripts/regen_vpr.py -j 4 --cerastes S/il-analyst/bin/cerastes` (binaries copied aside, `SHA256SUMS` there; `verify` lowers in
process, so the base `env.sh`'s `CERASTES_FE` plays no part). It wrote 13,067 and missed 19: the `tests/vlibc/negative` fixtures, because the
`vlibc_source_fixture` directory is compiled into the binary as this worktree's. Those 19 were run from this worktree (its `tests/vlibc` is
unmodified: `git status`) with `--only` into `regen1-fix/` and copied into `regen1/`. All 19 are identical to base by `unland.py`.

## One landed method (`st1/loop_return_inside_bad_postcondition.vpr`, body)
```
  while (v_i__1 < v_n__0)
    ...
  {
    if (v_i__1 > 5) {
      res := v_i__1
      goto l_ret__1
    }
    assert !(((v_i__1 + 1) < (-2147483648)) || (2147483647 < (v_i__1 + 1)))
    v_i__1 := v_i__1 + 1
  }
  res := 0
  assert res < 3
  goto l_end
  assert false
  goto l_end
  label l_ret__1
  assert res < 3
  goto l_end
  label l_end
}
```

## Not run / next
No Silicon run, no lint, no freeze (yours). Next, when you resume me: step 2, `selftest_cases90.inc` with the three added cases and their failing twins.
No process of mine is left.
