# Audit A, second reading, Part 1 (question 2236): the two must-fail tests that verify on `a1`

Snapshot `a1` = 359f3d1f7a (`refs/tmp/s19-s1-a1`), base 6a648313a2. S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s1.
Probes `$S/audit-a2/p`, `p2`, `p3` (suffix `_w` written as wrong, `_r` as right; `k05`, `h02` carry `_w` and are right); hand-edited Viper `$S/audit-a2/e`; lane runs `aud2-b1-a1`, `aud2-b1-base`, `aud2-b2-a1`, `aud2-b2-base` (tables in `$S/lane-runs/`); local repeats `$S/audit-a2/loc`, the same outcomes.

## Verdict

**Blocking: none. No wrong program verifies on `a1`** (50 probes written as certainly wrong, all refused; section (c)).
| test | the program | base's error | `a1` |
|---|---|---|---|
| `call_keeps_owned_result_pin.c` | **RIGHT** | a false alarm, as its header says | verifies, correctly |
| `const_stat_struct_lend_live_keep.c` | **RIGHT** | a false alarm; **its header is wrong** | verifies, correctly |

Neither `expect:` line can stay on `a1`. Changing them is invariant 1: the owner's word, not an agent's.

## (a) The programs

**1. `f(p, y)`, `pick(y)`, `ensures owns(*p)`.** `f` takes `owns(*p)` and `owns(*y)`, gives `*y` with a share of its liveness to `pick`, and promises `*p` only. That `y` is not given back stands in `f`'s own contract, so its caller is told. Who loses what: the caller loses `*y` and `f`'s share of `y`'s liveness; `*p` comes back whole with the share `amt_0` that `f` took for it. Nothing false is said.
**2. `holder(p)`, `watch(p)`, no `ensures`.** `holder` takes a share of `p->m1` and of the object's liveness and promises neither back; `watch` keeps a part. The base's error is not about `p` at all: it reads "`holder` does not give back the share of the `const` object `A` it holds", at the row `perm(lvloc(GB_A).lv) >= write/2`. The header ("the holder cannot give its `reads` back at its `return`") describes another program, the one with the `ensures` (my `h01`, which is refused).
The model that refuses it, `p` inside `A`, has no caller: `holder(&A)` needs `write/2` for `A`'s group and `amt_0` beside it, `program_start` makes `write/2` once; `h05` (`main` calls `holder(&A)`) is `permission` on both binaries.

**A caller, and an implementation of the callee, that would misbehave.** To misbehave, `*y` (or `p`'s object) must end, be freed or be reused while the callee uses what it kept.
- By the callee: it holds a fraction of the liveness, so it can end nothing. `eat(int *a)` with `owns(*a)` that calls `free(a)`, `watch` that frees `p`, `watch` that reads `p->m0`: refused on `a1` (`k50`, `h50`). A `pick` that stores `a` in a global (which its contract then names), writes it and returns it verifies (`k51`).
- By the caller: every caller that ends, frees, reads or writes the object afterwards is refused on `a1` (`k02`, `k03`, `k11`, `h03`, `h03b`, `h04`, `h07`).
- So none exists. Closed programs with bodies for `pick` and `watch` and a `main` that keeps using what it still holds verify on `a1` and are false alarms on the base (`k01`, `h10`); both run clean under gcc's ASan and UBSan, and so does the test's own `f` linked with a `pick` that keeps the pointer and writes through it later.

## (b) The line, and the argument

**The line** is the cap, `mn__2 := (mn__1 < amt_1) ? mn__1 : amt_1` (test 2: `amt_0`), record 0086 item 3, `lend_caps` (a1 `src/vir/lower.cpp:22912`, the cap at 22948). The rest of the diff only names the amount. The base lends half of `perm(..)`, which in the model where the two places share a block counts the OTHER holding too (`amt_0 + amt_1`; `write/2 + amt_0`), and so may give away part of the share that must stay.
Reproduced in Silicon with hand-edited text (`e/`, `sil.sh`; k = test 1, h = test 2; the same outcomes for both):
| edit | outcome |
|---|---|
| base + "the two blocks differ" | verifies: the base's error lives in the one-block model only |
| base + "the two blocks are one" | the base's error |
| `a1` + "the two blocks are one" | verifies |
| `a1` + either assumption + `assert false` at the end | fails: neither model is empty |
| `a1`, the amount ANY value in `(0, amt_j)` | verifies |
| `a1`, the amount any value below what is held | the base's error |

**The argument holds.** It needs that every callee is proved for every amount in `(0, write)`:
- Over all 18,904 files of `a1`'s regeneration (33,188 methods with amounts) each amount formal has exactly `requires none < amt_k && amt_k < write`, and stands in no `requires` otherwise than as `acc(.., amt_k)` (scripted scan; 0 exceptions).
- Held groups are the one FIXED share (`write/2`, `read_only_share`, 16199). It is a precondition of its own beside the amounts, so a cap takes nothing from it, and it is why less lent is the safe direction.
- `static` locals: their atoms take ordinary amounts, bounded the same way. Function pointers: `fnptr_call_<k>` and `fnptr_ext_<k>` have ordinary amounts and each implementer is called under them (`k30` right, `k31`, `k32` refused). `atexit` is documented as not supported (tutorial, `function-pointers.adoc` line 228) and has no contract; I ran no probe of it.
- For a function without a body the contract is trusted for all amounts, as before 0086.

## (c) Certainly wrong neighbours on `a1`

Test 1: both promised back `k04`, `*y` alone promised `k24`, `live(y)` taken and promised `k05c`, `p`'s own member kept `k09`, `watch(p)` then `owns(*p)` promised `k12`, a result claimed to be `y` `k18`, recursion `k25`, a loop `k21b`, through a function pointer `k31`, the caller's whole structure `k23`: `permission`. Written or read after the keep `k07`, `k07b`, `k10`, `k26`, `k03`: `permission`. Freed `k06`, `k11`, `k05e`, `k05g`: `invalid-free`. A local ends `k02`, `k08`, `k05d`: `lifetime`. `CERASTES_CHECK(0)` or `r != y` after the call `k16`, `k16b`, `k17`: `check` (no vacuity).
Test 2: `ensures reads(p->m1)` `h01`: exit 3 **with** its `permission` line; without the group `h01b`: `permission`. `live(p)` and `owns(p->m1)` in both lists `h02b`, `h02c`, `h16`, `h18b`: exit 3 with a `permission` line. The object ends `h03`, `h03b`: `lifetime`. Freed `h04`: `invalid-free`. Later write `h07`, `h17`: `permission`. `watch(&A)` after `watch(p)` `h20`: `permission`. `check(0)` `h13`, `h15c`: `check`. `watch(&A)` alone beside a parameter `h06`: exit 3 alone.
C++20, seven of them (`x_*`): the same categories. Every exit 3 above is exit 3 on the base too.
**Verifies on `a1`, not on the base, and is right:** `k05` (`owns(*y)` taken, `live(y)` promised after `pick(y)`): `f` still holds a share, so the object is alive; without `p` the same function verifies on the base (`k05b`), and callers that free or end `y` are refused. Also right and new on `a1`: `k01`, `k13b`, `k15b`, `k19b`, `k21`, `k28`, `k30`, `h10`, `h12`, `h14`, `h15b`, `h18`.

## Should fix (none blocks)

1. **Must-fail twins to put in their place, if the two tests flip** (invariant 2). One user category and no internal check on `a1`: `p2/h20_group_and_param_w.c` for test 2 (`watch(p); watch(&A)`; the base gives the same error), `p/k09_member_kept_w.c` or `p2/k24_ens_y_only_w.c` for test 1. The mutant that test 2 was listed as the only one to kill ("lend, liveness, beside a structure", the empty `if`, `internal/pending/s15/s2/rows.md`) is still killed on `a1`, by `const_stat_struct_lend_loaded_keep.c`: with its split dropped from the text Silicon adds `watch`'s precondition error, exit 3 (`e/n1`). `h20` does not kill it (`e/m3`); test 2's own text and its verifying twin no longer need the split (`e/m4`, `e/m2`). The liveness row at the `return` keeps `const_stat_struct_keep_live.c`.
2. **Question 394 is only partly mended; the record and pages must not say "mended".** Still a false `permission` on `a1`: a third keeping call (`k19`, `h14b`: each lends half of `min(held, amt_j)`, not of what is left of `y`'s own share), and two places of ONE parameter, by the order of the atoms (`k13` `owns(b->s) && owns(b->y)`, `watchi(&b->y)`: refused; `k13b`, the same with the atoms swapped: verifies), because the cap is the FIRST atom of the parameter, not the one that holds the lent place; `k22` too. All refused on the base. Smallest repair for the order: prefer the atom whose member path covers the lent place; any choice is sound.
3. **Texts that the flip makes stale:** `doc/modules/ROOT/pages/memory.adoc` line 2683 ("A known limit"), `internal/notes/m8.md` line 1177, record 0081 line 247, test 2's header.

## Notes

4. `h15` (`if (p == k) watch(p);` with `k = &A`, `ensures reads(p->m1)`): exit 3 on both, but `a1` loses the `permission` line that the base prints beside it. The `ensures` row asks for `amt_0` and the group's row for `write/2`, neither for the sum, so only Silicon's own check refuses it. Older gap; it belongs to question 2234 (Part 2).
5. `const_stat_struct_lend_loaded_keep.c`, the same function over `*pp`, is a false alarm of the same kind; no cap applies to a loaded place, so it stays refused and its `expect:` line stays true.

## Not measured, not looked at

`k40` on the base (a `static` local beside test 1; over its time limit; `a1`: `permission`, 87 s). `h02` is right and exit 3 on both. Test 1's and 2's neighbours in C++20 beyond the seven. `lower.cpp` beyond `lend_caps`, the amounts in `call_atoms` and `own_live_perm`/`less_kept_statics`. Part 2.
