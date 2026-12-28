# test-mutator-d, report 1: the tests of Part G2's last fixes and of the re-read's should-fix (2026-12-26)

**Outcome: 49 files stand in `$S/g2-wt/tests/memory` (14 positives, 35 in `negative/`), all green on frozen `g2b`.** One open item for you: the Viper lint refuses one correct shape (section 2). `$W/src`, README, doc and scripts untouched by me. counsel calls: none.

## 1. Runs [R]
- Full run (`test-mutator-d/run_all_g2b.log`): every `const_stat_*`, `const_obj_*` and `const_*` doc example, 383 files, frozen `g2b`, both modes, 3 jobs through `memrun`: **1145 passed, 0 failed**, native-ok clang 208 / GCC 208. **None over 60 s** (slowest 56.7 s `const_stat_struct_nested.c` c23, then 49.2 s and 48.4 s; other sessions' provers were running).
- After it (`run_last.log`): the 8 new `rejected` files and the reshaped `lend_loaded` trio, g2b: 23 passed, 0 failed; their Viper lint-clean. So 391 files in all.
- The 9 lend positives on frozen `g2a` (before il-analyst-l-c's fix): all 9 fail in both modes (`run_g2a.log`, 18 runs), so each pins the fix.
- `--check-headers`: 14633 of 14633.
- Not run: `check.sh`, `viper_mutate.py`, `run_contracts.py` on the new programs.

## 2. Lint refuses a correct program (for lint-owner) [R]
`scripts/lint_viper.py` of `g2-wt` (17:01) over the full run's Viper: 554 files, **8 reports, all in one shape** (`lint_all.log`): a `main` that calls a holder whose contract is `cerastes_reads(*pp) && cerastes_live(*pp)` ("rows of a read-only block's group ... with no brace, label" and "the call of `f_holder__1` ... asserts the rows of their groups first"). il-analyst-l-c report 1 section 7 named it (probe f31). The programs verify.
**I reshaped `const_stat_struct_lend_loaded{,_wrong}.c` so that `main` does not call `holder`** (the lend inside `holder` is still pinned; a comment in `main` says why). The original form is in `test-mutator-d/lint-repro/`: restore it when the lint accepts it.

## 3. What stands
- **Lend** (`const_stat_{struct,scalar}_lend_*`, 9 positives, each `_wrong` and `_keep`): member (v03), other type (v07), beside a scalar (v10), callee holds too (v03h), loop (f03c), `owns` (f11), `live` (f09), returned pointer (f26), loaded pointer (f31).
- **Through a local:** `const_stat_struct_through_local.c` and `_result_store`, `_member_store` (`permission`).
- **Contract well-formedness:** `const_stat_struct_contract_wf.c` and `_zero`, `_overflow`, `_unrelated` (not vacuous), `_requires_wrong` (`precondition`).
- **edg-backend-c's three pairs** (fn_value, fn_value_constexpr, static_assert), changed to be warning-free: fn_value is now c23 and c++20 and has no `!T.f` / `if (T.f)` forms; `(void)x` replaced by uses.
- **Re-read's should-fix** (`const_stat_struct_reject_*`, 8 files): `fn_convert.c` (c23 and c++20) and `fn_convert_constexpr.cpp` (initializer, assignment, argument); `fn_contract_constexpr` (`requires`, `ensures`); `fn_pure_constexpr`; `fn_init_constexpr` (global, `static` local); `static_assert_callback`; `later_pointer`; `member_bound`. All `cerastes-unsupported_expression`; the `pure` one also `cerastes-call_in_annotation` on the same line.

## 4. How the expectations were made
- Keepers: **measured.** A callee that keeps `reads(p->m)` in straight-line code gives exit 3 beside `permission` when a `const` structure or scalar is held (audit-g3 note 5; with a held `const` ARRAY it is `permission` alone, probe `probe/karr.c`, base and new). So the four member keepers call the callee in a loop, and the `live` and loaded keepers give the holder no `ensures`. The loop keepers and the returned-pointer keeper expect TWO `permission` rows at the line, as measured. Their headers say so.
- Rejected tests: tag and line as g2b prints them (as asked), shapes from audit-g3's probes.
- The other twins were written before their first run; `wf_zero` was then reshaped to fail for one reason.

## 5. Found, not fixed (each fails closed or is a message)
1. `const_stat_struct_reject_fn_pure_constexpr.cpp`: the message says `a call to "inc" is not allowed` where the source has no call (`T.f != nullptr`).
2. A `live` keeper beside a held structure reports "`holder` does not give back the share of the `const` object `A`", though the program never passed `A`.
3. C: over a folded callback member `!T.f` and `if (T.f)` draw the front end's warning #236, and `T.f && T.none` is `cerastes-constant_logical_operand`. Accepted or refused as before; only not in a warning-free test.
4. A caller cannot even discard the result of `const int *first(void)` with no contract (`lifetime`); the same on the base with no `const` object (`probe/first.c`). So the positive defines `first` (`return p;`) and does not call it.
