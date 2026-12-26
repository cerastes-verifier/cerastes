# il-analyst-d, report 1 (S15 session 1, 2026-12-25): the freeze of an array by `fz_arr_T`

## Outcome
Built and proved. Nothing is open in my files.
[R] At 12:30 local `lint_viper.py` refused `fz_arr_int` in heap and predicate programs (record 0067 item 16, "0 `label l_end`"); `lint_viper.py` was changed at 12:33 (lint-owner) and the same files, with every `cof_*` file, are clean at 12:40.

## Built (src/vir/lower.cpp, src/viper/selftest_cases105.inc)
- `array_freeze_method` (the record's text, `has_body = true`, empty `decreases`), `array_freeze_site` (key `fz_arr_<t>` in `alloc_at_`, once per cell type, only where a freeze calls it), the call in `freeze_rows`
  behind the two marked rows (also on the `switch` edges). Scalar leaves keep their `exhale`. `r` = the array's variable, or the `fz__<n>` local the marked rows already need (kept: simpler).
- Map: `requires` lines `not.wellformed`; `ensures` lines `not.wellformed`, `postcondition.violated`; the call `call.precondition`; all `internal`.
- Count assert: an internal error unless N is the count passed to `alloc_arr_<t>` (recorded per local) or, for a member, the structure type's bound at that path.
- Cases: `cof_array_types` (two element types, one method each), `cof_array_measured` (recursive caller with `decreases`), `cof_array_store_last` (store into element 2 after the freeze: must fail, `permission`);
  `cof_array` pins the whole method text with the blank line above its head (no trusted tag) and `{` `}`; `cof_scalar` pins that no method exists.
- No change to `lowered.*`, `emit.cpp`.

## Proof [R]
| what | result |
|---|---|
| build (`-Werror`), `format.sh --check` | ok, 166 files conform |
| self-test (`st.log`) | 5450 lowering + 1712 rejection cases, 0 problems |
| the 10,734 `base/st` files | byte-identical (sha256sum -c) |
| Silicon, every `cof_*` (`sil/`, `sil2/`, check.py) | 82/82 and 1/1, 0 mismatches |
| `cl.c` (driver, c23 and c++20) | verified; diff to `cl_frozen.vpr` = the method, the call, the `internal` rows, the two exact exit rows |
| frozen array beside an owned list (`const_obj_local_beside_list.c`, has 1 predicate, so `--exhaleMode=2`: silicon.cpp:90) | verified in both modes |
| lint over all `cof_*`, the probes (one predicate program, one heap program), lint as of 12:33 | clean |

`dyn_arrays_const.c`, driver, one after the other on this machine (`dyn/times.txt`; other sessions' load 6 to 21):
| mode | base | new | l2 |
|---|---|---|---|
| c23 | 19.4 s | 19.5 s | 191.3 s |
| c++20 | 27.6 s | 22.8 s | 260.9 s |
All six: verified.

## Driver output for an altered method (private binary `alt/cerastes`, `FZ_ALTER`, program `probe/carr.c`; unaltered: `verified`, exit 0)
`claim` (an extra `ensures` that every flag is set), exit 3:
    probe/carr.c:7: internal check: Silicon's own check of the contract of the method that ends the initialization of a `const` array of `int` (cerastes bug: Postcondition of fz_arr_int might not hold. Assertion (forall k: Int :: ... d_int) might not hold. (program.vpr@45.11--45.103))
`norequire` (the flags' `requires` removed), exit 3:
    probe/carr.c:7: internal check: well-formedness of the contract of the method that ends the initialization of a `const` array of `int` (cerastes bug: Contract might not be well-formed. There might be insufficient permission to access loc(block_of(r), k).d_int (program.vpr@43.11--43.139))

## Not done, and why
- No permanent case with a wrong method: every self-test output is linted by check.sh, and the lint pins the text. Silicon's refusal of a wrong one is shown above by hand.
- Not run: `run_tests.py`, `run_selftests.py`, any regeneration, `unfreeze.py` (edg's: its `fz_method` text reads the same as mine by eye).
- `part-l-rows.md` updated (header, sections 1, 5, 8, new 9).

## Counsel calls
None of mine (counsel report 1 was the orchestrator's; changes 1 and the N assert taken). Processes left running: none. Verifier runs: at most 2 at a time, through `memrun`.
