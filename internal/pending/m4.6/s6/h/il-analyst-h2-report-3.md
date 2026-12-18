# il-analyst-h2 report 3 (the four self-test cases whose views the lint refused)

**Outcome: done.** The four cases' views now have the shape the `hc_*` cases use; nothing else changed. [R] throughout.

## My lines
- `src/viper/selftest_cases46.inc`: `h1a_check_char_element` and `h1a_check_signed_char_element` now call `heap_alloc_counted_view(k, "malloc", k.u8 / k.i8)` (the counted view with the pinned reason text, `requires 0 <= n`) instead of `cview(k, .., 0)` (its text "libc: malloc_n ... record 0065 item 16" has no `typed view:`). `cview` itself and every rc case that uses it are untouched.
- `src/viper/selftest_cases70.inc`, `mixed`: the two views are named `"malloc"` (were `"malloc_n"`, `"malloc1"`): `heap_alloc_counted_view(k, "malloc", ct)` and `heap_alloc_view(k, "malloc", ct, false)`; Viper names `f_malloc__0` (counted) and `f_malloc__1` (one-object). Comment added. The rootcase's `malloc1` view (an rc case, no output) is untouched.

## Evidence
- Build `cerastes-vir-selftest` under the lock, no error or warning lines. Self-test into fresh `$S/il-analyst-h2/st6`: "4626 lowering cases written, 1282 rejection cases checked, 0 problems".
- `diff -rq $S/h/st $S/il-analyst-h2/st6`: exactly 8 lines, the .vpr and .map of `h1a_check_char_element`, `h1a_check_signed_char_element`, `hcmix_one_and_n`, `hcmix_one_and_n_two_functions`; nothing else. The diff for `hcmix_one_and_n.vpr` is the routine names and tags only (`malloc_n`/`malloc1` -> `malloc`, `f_malloc_n__0` -> `f_malloc__0`, `f_malloc1__1` -> `f_malloc__1`, the two `__wf` names, the two call lines).
- Lint: `CERASTES_JOBS=1 python3 scripts/lint_viper.py st6/{h1a_check_char_element,h1a_check_signed_char_element,hcmix_one_and_n,hcmix_one_and_n_two_functions}*.vpr`: "lint_viper: 5 files clean" (the glob also matched `hcmix_one_and_n_two_functions`'s prefix once more; all clean).
- Silicon (`il-analyst-h/runsil.sh`, one at a time): `hcmix_one_and_n_two_functions` rc=0 (2.9 s), `hcmix_one_and_n` rc=0 (3.3 s), `h1a_check_char_element` rc=0 (2.4 s): all verify, as before.
- `scripts/format.sh --check`: 135 files conform. No process left running.
