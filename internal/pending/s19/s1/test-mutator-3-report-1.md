# test-mutator-3, report 1: Part A's tests are in the tree (S19 session 1)

**Outcome: 31 files (12 positives, 19 twins) are in `$W/tests/memory/` and `negative/`, untracked and not staged. All give their expected outcome on `a1` in C23 and C++20 (lane): every positive "verified", every twin exactly one diagnostic, at its line and of its category.** None needs over 20 s, so nothing goes to `tests/long/`. **No `expect:` line of a draft was corrected.** `--check-headers`: 16622 of 16622 ok. The `native-ok` positives compile with gcc and clang (`tools/tm_native.sh`).

How run: `cerastes verify` of the frozen `a1` per file and mode, `-j 2`, diagnostics compared by script (lane-runs `tm3-a1`, `tm3-d1`; rows: `tm3-b1`, `tm3-e1`, C23). `run_tests.py` itself did not run them (only `--check-headers`); no mutation run; `tests-b/` untouched.

## The new pair `call_lend_unsequenced` (question 2231)
- Positive: two functions with `keep(p) == keep(p)`; one holds `reads(*p)` and reads after, one holds `owns(*p)`, checks and reads after. Twin: the second writes `*p` after (`permission @ L25`).
- My first form (owner of the cell only) **verified but pinned nothing**: a hand-edited `.vpr` with the second amount bound early also verified (`tm3-c1`), since the fractions never exhaust a cell held at `write`. With the `reads` caller the same edit fails at the read, `perm(v_p__0.v_int) > none` (`tm3-c2`).
- Emitted form: the first call keeps its named amount (only rows stand between), the second is written out.

## Header text changed (comments only, no `expect:` line)
- Draft headings "Named amounts"/"Capped amounts" now cite items 1 to 4.
- `call_lend_repeated`: says the second amount of one expression stays written out.
- `range_empty_more`: says two rows with one message fail.
- `static_locals_hooked_same_global`: claimed to pin the sum term; it fails at the separation row. Now says so.

## Table (seconds C23 / C++20, box loaded, load about 120)
| Positive (verified) | s | Twin | Expected | s | Failing Viper row (C23) | Item |
|---|---|---|---|---|---|---|
| call_lend_local_range_cell | 8 / 7 | _borrowed | permission L18 | 7 / 7 | `perm(v_p.v_int) == write` | 3 |
| | | _kept | permission L20 | 7 / 7 | `perm(p_p.v_int) == write` at the return | 3 |
| call_lend_param_atoms | 6 / 6 | _kept_local | permission L43 | 6 / 6 | write row of `x`: `!(perm(v_int) != write \|\| perm(d_int) != write)` | 1 |
| | | _kept_parameter | permission L52 | 6 / 6 | the same, `*p` | 3 |
| | | _read_member | permission L34 | 6 / 6 | `perm(loc(member(v_p,1),0).v_int) == write` | 1, 3 |
| call_lend_range_empty | 8 / 8 | _borrowed | permission L18 | 7 / 7 | `forall k .. acc(.v_int)` | 3 |
| | | _more | permission L22 | 8 / 8 | two: `offset + n <= len` and `forall k .. acc(.v_int)` | 3 |
| call_lend_range_local | 12 / 12 | _kept | permission L21 | 12 / 12 | `forall k .. acc(.v_ulong)` at the return | 3 |
| call_lend_repeated | 7 / 7 | _freed | permission L72 | 7 / 7 | `perm(v_p.v_int) == write` after `free` | 1 |
| call_lend_struct_eight | 15 / 16 | _missing | permission L60 | 15 / 15 | `perm(member 7 .v_int) > none` | 2 |
| call_lend_two_paths | 6 / 6 | _borrowed | permission L22 | 6 / 6 | `perm(v_g.v_int) == write` | 4 |
| | | _copy_twice | permission L31 | 6 / 7 | the same, second `put` | 4 |
| | | _given_twice | permission L23 | 7 / 7 | the same, second `put` | 4 |
| call_lend_unsequenced | 7 / 7 | _write | permission L25 | 7 / 7 | write row of `*p` | 1 |
| call_static_locals_hooked | 14 / 14 | _one_global | permission L65 | 13 / 14 | `perm(loc(GB_b,0).v_int) == write` | 5 |
| | | _same_global | permission L67 | 15 / 15 | separation `loc(GB_b,0) != loc(GB_b,0)` | 5 |
| call_ten_pushes | 17 / 18 | _count | check L72 | 19 / 18 | the `check` assert (`== 9`) | 1 |
| call_ten_pushes_param (first measured) | 18 / 19 | _count | postcondition L60 | 20 / 20 | the `ensures` assert (`== 9`) | 1, 3 |
| call_two_given_results | 7 / 7 | _destroyed_twice | permission L46 | 7 / 7 | `perm(member 0 of v_r .v_int) == write` | 4 |

## For the orchestrator
- **No twin fails at an amount row, a cap or a sum row**: the failing rows are atom, separation, contract and `check` rows. Items 3 and 4 only lower an amount, so the positives are what pin them (they need the cap), and a mutation run may report cap or amount rows as survivors. I see no twin that could make the item 5 sum term fail (amounts are fractions of what is held); this is reasoning, not measured.
- No counsel call. Nothing of mine is left running.
