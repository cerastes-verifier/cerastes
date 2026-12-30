# Viper of the re-read of the quantifier lint (S19 Audit QL2)

The lowering's own text of one program each (`--cerastes_verify_selftest=silicon_timeout --keep-vpr`, S19 session 2's Commit 2 build), read by
`QuantifierAuditTests` of `scripts/test_lint_viper.py`, which makes the audit's edits of each.  The map beside each file names its C++ source by base name.

| File | The program |
|---|---|
| `e9` | two quantified `ensures` of a `pure` function, `forall(taut2, a, n) || r` and `r || forall(past, a, n)`: the first clause prints a spare framing row |
| `g1x` | a `check` of `x > 0`, then a member claim under `x > 0 ? .. : true` |
| `g3` | the same of a plain array in loop invariants |
| `n1x` | a member claim in a `check` under `!g` |
| `k5b` | a member claim under a guard that reads memory |
| `k4t` | a loop invariant that reads `b[0]` beside the quantifier |
| `k8l` | a loop invariant that reads `b[0]` in the quantifier's argument |
| `n6r` | a `do ... while (0)` with a clause before the quantified one: the marked rows stand inside `if (S) { .. }` |
| `w1` | a `check` of `x > 0`, an assignment of `x`, then a member claim under `x > 0 ? true : ..` |
| `w4` | the same with a claim without a guard |
| `l3` | a `goto` over a `check` of `g` to a label, then a member claim under `g \|\| ..` |

`w1`, `w4` and `l3` are Audit QL3's (the frozen build `d1` of S19 session 2).
