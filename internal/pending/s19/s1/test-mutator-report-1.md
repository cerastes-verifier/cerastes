# test-mutator, report 1: table T-0 (S19 session 1)

**Outcome: every entry of §3 still fails on the base (none is closed).** Three facts differ from the plan's text:

1. **E12: yes, two user `permission` errors are printed in `ok2`** (L18, its closing brace: "returns without owning `**pp`" and "`*pp`") before the internal check at L15, in C23 and C++20. `f2` has none. By Part C's branch this is M4.8's note, not the `atom_returns` change. Both errors are themselves false (adding the tie verifies 2 functions). Triage §12's "E12 shows no user error first" does not match this run.
2. **E2: the SIGSEGV starts far below 4,095 cells.** 2,048 cells (32 members of `struct in`, 64 of them) crashes (signal 11, 2 s, both languages); 1,536 does not crash (no verdict in 300 s). Measured on this nested shape only.
3. **`consumed_beside_global.c` is not exit 3:** it is exit 1, a false `permission` (L19, "returns without owning `n`").

Base: `build/s19/s1/frozen/base/cerastes` (6a648313a2). Runs on clang4's lane (limit: the tool's `--timeout=300`; harness 340 s), jobs `tm-t0-*`; tables in `$S/t0/tables/`, programs in `$S/t0/` (generator `$S/t0/gen.py`). The box was loaded (1-minute load 35 to 100 of 172 threads), so the seconds are upper values. "no verdict" = the tool's own 300 s limit. Peak is the run's memory as the lane reports it.

| Entry | Program (`$S/t0/`) | C23 | C++20 |
|---|---|---|---|
| C5 | `c5_push4.c` (control) | verified, 9 s, 1.5 GB | verified, 10 s, 1.3 GB |
| C5 | `c5_push10.c` | no verdict, 8.9 GB | no verdict, 8.1 GB |
| C10 | `c10_n2.c` / `c10_n4.c` | verified 6 s / 18 s (2.5 GB) | verified 7 s / 19 s |
| C10 | `c10_n6.c` | no verdict, 9.3 GB | **verified, 277 s**, 9.7 GB |
| C10 | `c10_n8.c` | no verdict, 11.1 GB | no verdict, 11.3 GB |
| E19 | `pre/m4e.c`, `m4f.c`, `m9.c` | exit 3, "cerastes bug: precondition of `blk1`/`blk2`/`blk_adv`" (L15, L13, L11), 16 to 30 s | the same |
| E19 | controls `m4g.c`, `m4d.c` | verified 34 s, 84 s | verified 35 s, 87 s |
| E20 | `pre/ie11_two_gets_no_static.c` | exit 3, precondition of `give` (L10), 8 s | the same |
| E3 | `pre/two_made_two_destroyed_exit3.c` | exit 3, precondition of `obj_delete` (L9), 13 s | the same |
| E3 | `pre/consumed_beside_global.c` | exit 1, `permission` L19 (false), 8 s | the same |
| C3 | `c3_static4.c` (174 KB of Viper) | not measured (340 s harness limit), 8.6 GB | no verdict, 9.0 GB |
| C3 | `c3_static8.c` (785 KB) | no verdict, 12.0 GB | no verdict, 11.7 GB |
| E7 (i) | `e7_literal_call.c` (`g(a, 3)`) | exit 3, "the pointer a quantified read subscripts is not a variable", reported at L18 (`g`'s `requires`), 1 s | the same |
| E7 (i) | control `e7_variable_call.c` | verified 10 s | verified 11 s |
| E22 | `pre/h_first_ptr.c`, `m_r11b.c`, `n_first_global.c` | exit 3, "a read the bound variable does not index in a quantifier of a `check` reached lowering", 1 s | the same |
| E22 | `pre/chk0.cpp`, `chkd.cpp` | (C++ only) | the same exit 3, 1 s |
| 2200 (i) | the six `forall_reject_*` pins | rejected (exit 2), each | the same |
| E2 | `e2/e2_16_*`, `e2_32_*` | right verified, wrong exit 1: 10 s; 54 s / 53 s | 16: 10 s; 32: 54 s / 51 s |
| E2 | `e2_40_*` | verified 114 s / exit 1 117 s | not run |
| E2 | `e2_64`, `128`, `256`, `512`, `1024`, `1280`, `1536` | no verdict (right and wrong; 1.9 to 7.6 GB) | the same |
| E2 | `e2_2048_*`, `e2_4095_*` | **crash (signal 11)**, 2 s | the same |
| E6 | `e6_cond_index.c` | exit 3, "Prover warning: ... 'not' cannot be used in patterns", 6 s | the same, 7 s |
| E5 | `pre/x24_...c` / `x25_...c` | exit 3: precondition of `sinki` (L16) / returned pointer well-formed (L15), 7 to 8 s | the same |
| E12 | `e12_no_tie.c` | exit 3 with the two `permission` errors above, 7 s | the same, 8 s |
| E12 | `e12_tie.c` | verified 7 s | verified 6 s |
| self-test | `cerastes-vir-selftest --help` (run locally in `$S/t0/selftest-cwd`) | exit 0, writes 6,216 cases into a directory named `--help` | n/a |

**E2 and question 2208:** the largest pair that ends within 60 s is **32 cells** (about 54 s under load, so close to the line); 40 takes 115 s. 48 was queued at the time of writing.

## Part D: the base's time (no cause looked at)

| Entry | Program (`$S/t0/cost/`) | C23 | C++20 |
|---|---|---|---|
| C4 | `i01_owning_both_correct.c` | no verdict, 7.4 GB | no verdict |
| C4 | `four_outputs_no_verdict.c` | no verdict, 5.8 GB | no verdict |
| C11 | `w4_pass` / `w4_wrong` / `w4_unwritten` / `w4_writes_only` | 0 in 28 s / 1 in 121 s / 1 in 56 s / 0 in 14 s | pending |
| C11 | `w8_pure_only` / `w8_writes_only` / `w8_nocheck` | 0 in 5 s / 0 in 246 s / 0 in 262 s | pending |
| C11 | `w8_pass`, `w8_wrong`, `w8_unwritten` | no verdict | pending |
| C12 | `call_struct2_cell_R` / `_Wa` | 0 in 153 s / no verdict | 0 in 150 s / 1 in 300 s |
| C12 | `call_struct3_keep_R` / `_Wa` | 0 in 23 s / no verdict | pending |
| C13 | `l1.c` | no verdict | **1 in 164 s** |
| C13 | `s1h.c`, `z01_two_members.c` | no verdict | pending |
| C14 | `j06t.c` | 1 in 211 s | 1 in 225 s |
| C14 | `c12t.c`, `d6s.c` | no verdict | no verdict |
| C14 | `pf5.c` | no verdict | pending |

**Pending** (the jobs go on by themselves on the lane): `$T/lane_run.sh wait tm-t0-cost20`, `tm-t0-e2m` (48 cells), `tm-t0-ctl`. Read `table.tsv` over ssh for large jobs, since `fetch` also copies the Viper (hundreds of MB). `cost20` has about 15 runs left on the shared slots; if others need them, edg-backend can stop it.

## Part A drafts, `$S/tests-a/` (not in `tests/`)

| Item | Must verify | Must fail |
|---|---|---|
| C5 | `call_lend_repeated.c` | `negative/call_lend_repeated_freed.c` (`lifetime`, L72) |
| ten calls | `call_ten_pushes.c` | `negative/call_ten_pushes_count.c` (`check`, L72) |
| C10, eight members | `call_lend_struct_eight.c` | `negative/call_lend_struct_eight_missing.c` (`permission`, L60) |
| E19 | `call_lend_range_local.c` | `negative/call_lend_range_local_kept.c` (`permission`, L21) |
| E20, E3 | `call_two_given_results.c` | `negative/call_two_given_results_destroyed_twice.c` (`permission`, L46) |
| C3 | `call_static_locals_hooked.c` | `negative/call_static_locals_hooked_same_global.c` (`permission`, L64) |

- **Checked so far:** all drafts pass the front end (no Silicon). `call_lend_repeated.c` verifies on the base in C++20 (8 s). Smaller control programs on the base give the three `permission` categories at the call or `return` line, both modes.
- **Not checked:** no draft has been run by `run_tests.py` (so `native-ok` is untested); the twins' own base runs are partly pending.
- **`call_static_locals_hooked` pair:** over the 8 GB cap of my control job on the base ("not measured (memory)"). Measure it after Part A before it enters `tests/`.
- **`call_lend_struct_eight` pair:** emits about 800 MB of Viper on the base; do not run it there. Measure after Part A.
- **Same-global twin:** the base refuses it with "passes `b` to `set_through` twice", so it tests that the pointer-and-global sum term stays; it does not reach a term between two different globals.

## What went wrong on the way

My first four lane jobs ran with 10 slots (more than the 8 for all agents); the coordinator reported the container at its 40 GB. Later jobs used 4. No row of my tables says "container memory". The control job's `-m 8` was too small for the C3 pair.
