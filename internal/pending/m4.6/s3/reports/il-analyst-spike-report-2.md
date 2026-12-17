# il-analyst-spike report 2 (which one-call `strcmp`/`memcmp` caller shapes are slow, and what dominates)

**Outcome.** With the contract of record 0075 item 14 (`bytes_equal` applied in `ensures`, no `ensures` of its own) and the function form
as built, the marked `permission` row kept: **only callers whose string arguments are the caller's own string parameters (case ii, no
`str_fz`) are fast** (B: 8.5 s). A local array and a parameter (D) is 23 s; two range parameters (C) 83 s; two local arrays (A) 117 to 133 s
(**the plan's 120 s rule fails or is borderline**), and a `memcmp`-like call over two 8-byte local arrays (M) is 139 s. Adding the first
`ensures` of item 14's helper (`!r || forall ...`) **makes it worse** (A: > 200 s at load 3.1). The solver statistics for (A) show the time
is spent in Silicon's quantified-permission machinery (`qp.psmValDef*`, 79 % of 6.8 M instances) and in about 20 program quantifiers over
`loc(block, k)` at about 36 000 to 44 000 instances each, not in one quantifier. Scratch: `build/m4.6/s3/il-analyst-spike/` (`c2/`, `vpr2/`,
`v3/`, `z3/`, `times.log`). No process of mine is running.

## Method [R]
Same as report 1 unless noted: programs `c2/<case>.c`; Viper from `build/m4.6/s3/base/bin/cerastes verify ... --keep-vpr=vpr2/<case>.vpr
--cerastes_verify_selftest=silicon_timeout`; `tools/tom.py strip` removes the body of every method except the caller `f_use_<K>__N` (the
callee `my_strcmp`/`my_memcmp`/`my_strlen` and all `__wf` methods; functions kept); **function form as built (no M1), the wildcard row
kept** (`v3/<case>.fn.vpr`; `A0.fn.vpr` is identical to report 1's `a.fn.vpr` after renaming the caller, checked with `diff`); `tools/sil.sh`
(Silicon as the driver starts it, 16 provers); one run at a time; cap 200 s. Case names: letter = caller shape, digit = the `bytes_equal`
variant: **0** = no `ensures` (as report 1), **1** = the first `ensures` of item 14, `!r || cerastes_forall(byte_same, a, b, i, n)` with a user
`byte_same(k, a, b, i, n)` = `!(i <= k && k < n) || a[k] == b[k]` (accepted by the baseline binary: Viper generated). Shapes (`c2/head.inc` is not
used; each file is self-contained): **A** two local `char[4]` from literals (`my_strcmp(x, y)`); **B** `use_B(const char *p, const char *q)`
requiring `cerastes_string` of both (case ii); **C** `use_C(p, m, q, k)` with `reads_range(p, m) && reads_range(q, k) && 1 <= m && 1 <= k && p[m-1] == 0
&& q[k-1] == 0` (case iii over a range); **D** one local array and one string parameter; **M** `my_memcmp(s1, s2, n)` requiring both
`reads_range(., n)`, ensuring both back and `(r == 0) == bytes_equal(s1, s2, 0, n)`, called once over two local `char[8]`.

## Table [R] (`times.log`, lines after "batch5"; every `rc=0` row's output says "finished verification successfully")
**The box was shared**: other agents' suites pushed the 1-minute load to 22 during this task. A time taken at a load above 4 is marked
(load) and is an **upper bound**, not a clean measurement; a "> 200 s" at a high load decides nothing about 60 s or 120 s.

| Shape | `bytes_equal` | Time | Load before | Reading |
|---|---|---|---|---|
| A two local arrays | 0 | 116.6 s (rerun); 132.9 s (report 1) | 1.22; 2.48 | noise about 15 s; straddles 120 s |
| A | 0, z3 `qi.profile` | 171.1 s | 3.74 | profiling overhead; only for the statistics |
| A | 1 | **> 200 s** | 3.08 | worse than 0 |
| B two string parameters (case ii) | 0 | 8.5 s | 2.29 | no `str_fz` at all |
| B | 1 | 13.1 s | 2.69 | |
| C two range parameters, `buf[m-1] == 0` | 0 | 83.0 s | 2.64 | |
| C | 1 | > 200 s (load) | 22.5 | inconclusive: not rerun in time |
| D local array + string parameter | 0 | 23.0 s | 2.69 | one `str_fz` application |
| D | 1 | 46.3 s (load) | 9.7 | upper bound; not rerun |
| M `memcmp`-like, two local `char[8]` | 0 | 139.2 s | 3.52 (rose to 6.0 during the run) | slightly inflated; not rerun |
| M | 1 | > 200 s twice (load 4.8 rising to 22.6; rerun at 13.3) | | inconclusive for 60 s and 120 s; not better than M 0 |

## Which shapes stay under 120 s / 60 s [R, with the load caveat]
- Under 60 s: **B** (8.5 s, 13.1 s), **D** with the plain `bytes_equal` (23.0 s; with the `ensures` 46.3 s but at load 9.7).
- Under 120 s but not under 60 s: **C** with the plain `bytes_equal` (83.0 s).
- **Not safely under 120 s**: **A** (116.6 s and 132.9 s; with the helper's `ensures` > 200 s) and **M** (139.2 s). So a `strcmp`/`memcmp`
  caller test that builds two local arrays from literals and calls once is over the plan's rule; a caller test written over string
  parameters (B) is far under it. [I] the vlibc `strcmp` has the same contract text as `my_strcmp` here; its callers have the same shape
  as this table (the vlibc `bytes_equal` carries the extra `ensures`: reading the table, the shipped helper is in the "1" column).

## Z3 statistics for A (task 4) [R]
`tools/silqi.sh` = the same Silicon run with `--z3Exe` a wrapper (`z3/z3w.sh`) that adds `smt.qi.profile=true` and writes z3's stderr to
`z3/qi.<pid>.log`; 17 provers' logs, the caller's is `z3/qi.327866.log` (2.9 MB; the other 16 are below 10 KB). Maximum count per name, summed:
**6 785 978 instances over 276 names.**
| Family (name) | Instances | Share |
|---|---|---|
| `qp.psmValDef<N>` (Silicon's value definitions of quantified-permission snapshot maps; 203 names, each 20 000 to 72 600) | 5 380 112 | 79.3 % |
| `qp.srp<N>` (12 names) | 326 224 | 4.8 % |
| `qp.psmDomDef<N>` (7 names) | 122 075 | 1.8 % |
| `v_schar-invOfFct`, `d_schar-invOfFct`, `k!1000`, `d_schar-permImpliesNonNull` (one each) | about 44 500 each | 0.7 % each |
| 20 program quantifiers named by source position (`prog.A0.fn.vpr@<line>@...`; 715 271 in all), each 36 000 to 44 400 | | 10.5 % together |

The program quantifiers with the most instances (line of `v3/A0.fn.vpr`): 71 `alloc_arr_schar`'s ensures `forall k ... !loc(block_of(r), k).d_schar` (44 380);
250 the caller's own assert of the `d_schar ==> -128 <= v_schar <= 127` row over the first string (43 690); 117/118 and 140/141 and 121 the callee
`my_strcmp`'s `requires`/`ensures` rows over `s1` (42 000 to 43 000); 51 `pf_bytes_equal`'s `requires` row over `a` (40 684); 254 the same assert over the second
string (37 297); 129, 149 and 150 the rows over `s2` (36 400 to 37 000). Every one has the trigger `loc(block_of(x), k)`. [I] Reading: there is no
single bad quantifier; every quantified-permission row over the same blocks is instantiated about 40 000 times and Silicon's snapshot-map
definitions for those rows (`qp.psmValDef`) carry 79 % of the work, so the cost grows with the number of such rows applied to the array (the callee's
rows, `bytes_equal`'s two read rows, the caller's own asserts, the marked row), as reports 2 and 3 of session 2 and report 1 found with other cuts. What
I did not measure: which of the 203 `psmValDef` names belong to `bytes_equal`'s application (their names carry no source position).

## Not done
Reruns of C 1, D 1 and M 0/1 at a load below 4 (the box stayed above 4 for most of this task; the batch started D 1, C 1 and M 1 at loads 10 to 22: their rows are marked);
the `psmValDef` attribution; any shape with a string literal as an argument; the `-m1`/M1 forms (not asked). I stopped my batch before C 1, D 1 and M 0 were repeated.
