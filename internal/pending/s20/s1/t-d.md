# T-D: rule D by hand texts (il-analyst-D, S20 session 1, 2026-12-29)

Method. Base = `frozen/base/cerastes` (6a648313a2), Viper regenerated with `--keep-vpr` under the silicon_timeout hook; the ghost and
conjuncts added by `il-analyst-D/ht.py`; direct Silicon with the driver's arguments (`--numberOfErrorsToReport 0
--numberOfParallelVerifiers 16`) through memrun (`il-analyst-D/sil.sh`), one run at a time.  Probes `t-d/probes/*.c` (writer
`gen.py`), base texts `t-d/base/` (the pin: `t-d/pin-c23.vpr`), hand texts and Silicon outputs `t-d/hand/<name>.{vpr,sil}`.
Hand texts, not an implementation: nothing here says what the lowering will decide. C23, except the pin, which was also run in C++20
(`pincpp_T1`: verifies, 11.5 s; base `pincpp_base`: 1 error, the `check`, 12.5 s).
"D" below = the two conjuncts given to the outermost loop, whether or not the rule allows it.

## The text (T1; `t-d/hand/pin_T1.vpr` against `pin_base.vpr`; ghost names in the hand texts differ)
    var li_v_i__1__0: Int                      // with the method's locals
    li_v_i__1__0 := v_i__1                     // right before `label lh_0`
    label lh_0
    while (..)
      ...the array places' conjuncts...
      invariant li_v_i__1__0 <= v_i__1
      invariant forall k: Int :: { loc(member(loc(block_of(v_v__0), k), 0), 0) } (((0 <= k) && (k < 3)) && (k < li_v_i__1__0)) ==> loc(member(loc(block_of(v_v__0), k), 0), 0).v_int == old[lh_0](loc(member(loc(block_of(v_v__0), k), 0), 0).v_int)
A ghost is needed: `old[lh_0](v_i__1)` is the current value (old reads the heap only).

## The pin and the wrong twins
| text | outcome |
|---|---|
| pin, base | 1 error, the `check` (vpr@127) |
| pin, D | verifies |
| loop starts at i == 0 (`t_start0`), D | 1 error, the `check` |
| `check(v[1].x == 4)`, element at i0 (`t_above`), D | 1 error, the `check` |

## Quantifier form (pin; 3 rounds interleaved, `t-d/pin-times.txt`; this machine, load 20 to 45: CPU seconds user+sys)
| form | CPU r1 r2 r3 | Silicon s r1 r2 r3 |
|---|---|---|
| base (fails) | 22.3 18.4 21.2 | 10.9 9.1 12.4 |
| T1 `((in) && (k < li)) ==> eq`, trigger the slot | 20.4 21.2 22.7 | 9.4 13.1 12.8 |
| T2 `in ==> ((k < li) ==> eq)` | 20.5 21.3 20.9 | 9.7 13.0 13.7 |
| T3 `0 <= k && k < li && k < N` | 19.9 21.6 21.0 | 9.6 13.8 10.9 |
| T4 = T1 with `li <= i` first in the invariant list | 18.8 20.0 21.3 | 7.5 9.3 11.1 |
| T5 trigger the field read `slot.v_int` | 20.2 22.8 20.4 | 9.8 18.2 12.2 |
All verify. No difference outside the load's noise. Recommended: T1 (it is `ap_quant`'s own shape).

## Five array loops of the corpus (clang4 lane, 4 jobs, 3 runs each; `t-d/loop-times.tsv`; texts by `il-analyst-D/auto.py`)
| test (tests/memory) | conjuncts added | base s (median) | with D s (median) |
|---|---|---|---|
| array_struct_loop.c | 1 leaf | 9 | 10 |
| const_mem_arr_loop.c | 1 | 10 | 10 |
| forall_struct_loop_fill.c | 2 (two methods) | 12 | 12 |
| global_array_struct_loops.c | 1 (global) | 8 | 8 |
| forall_struct_loop_main_global.c | 2 (two loops, global) | 13 | 13 |
All 30 runs verify. The lane's times are whole seconds.

## Nested loops (right programs: v[0] is never written)
| probe | text | outcome |
|---|---|---|
| `n_assign`: inner loop assigns i, does not touch v | base | 1 error, the `check` |
| | D on the outer loop only | `li <= i` not preserved (vpr@112): exit 3 on a right program |
| | D plus `invariant li <= v_i` (the OUTER ghost) on the inner loop | verifies |
| `n_store`: inner loop stores `v[i].x`, i not assigned inside | base / outer only | `check` / outer quantified conjunct not preserved |
| | both loops get the pair | verifies |
| `n_both`: inner stores `v[i].x` and assigns i | base / outer only | `check` / not preserved |
| | both loops get the pair | verifies |
The inner loop that does not touch `v` gets no array invariant at all (Viper frames v around it), so only `li <= i` is lost.

## Shapes where the rule gives NO conjunct: what happens if it is given
| shape (probe) | with D | reading |
|---|---|---|
| assigned twice, `i = 0` (`i_twice`) | `li <= i` not preserved | right program to exit 3: refuse |
| decreasing (`i_dec`) | `li <= i` not preserved | refuse |
| declared in the loop (`i_decl`) | `li <= i` not preserved (and the check) | refuse |
| address-taken, `*p = 0` (`i_addr`) | `li <= v_i.v_int` not preserved | refuse |
| second store `v[j].x` (`s_two`) | quantified conjunct not preserved | refuse |
| call that owns the leaf, `set7(&v[1].x)` (`s_call`) | quantified conjunct not preserved | refuse |
| unsigned / size_t index (`u_right`, `u_size`) | VERIFIES (base: `check`) | nothing goes wrong: see below |
| unsigned that would wrap, `i += 4294967295u` (`u_wrap`) | only the overflow error | wrap is itself an error (record 0022) |

## Statements around the increment and store forms (all with D; right programs)
Verify: `continue` with a `switch` around the increment (`c_cont`), `goto` out with a `break` (`c_goto`), `i++`, `++i`, `i += 2`, `i = 1 + i`,
`for`, `do while`, `signed char` index, `i += 1u` on an int, two leaves of one element, `v[i] = s` (lowered to leaf stores).
`v[i].x += 1; v[i].x++` (`s_cmpd`): the check is proved; 2 overflow errors are the program's own.
`i += 40000` on a `short` (`f_short_big`): the narrowing is checked (`conversion`), no wrap.
`while (i++ < 2) v[i].x = 5;` from 0 (`f_cond`): the check still fails (i0 = 0 keeps nothing): today's false alarm, not exit 3.
Gotos are forward only and never into a block (`goto_problems`, vir.h 2301): no other loop form than `while`.

## The lint
The base's `lint_viper.py` on `pin_T1.vpr` refuses line 110 twice: "not one of decision 0059 item 8's four conjuncts" and
"`old[label]` outside item 8's loop conjuncts" (`t-d/lint-T1.txt`). The `li <= i` lines pass.
