# il-analyst-l-c, report 1: the lend beside a held `const` scalar or structure (Audit G should-fix 1), and the fourth sites (2026-12-26)

**Outcome:** fixed in `$G/src/vir/lower.cpp` (`v03`, `v07`, `v10` no longer exit 3), 18 self-test cases added to `selftest_cases106.inc`. Four further sites of the same fault found and fixed (member lend to a callee that holds the block too; loop over a member place, with no lend at all; `owns` and `live` lends; pointers from calls). Some shapes still end in exit 3 (fail closed, section 4). Base programs: Viper byte for byte.
**Not only a split:** after counsel, two of the fixes are own amounts (record 0075 item 9's ghost amounts), because a split alone does not free a callee that holds the block, nor a loop [R: `p/v03h.c` exit 3 with splits only; `hand/split.vpr` fails].

## 1. What is built [R: the diff; line numbers of `lower.cpp` now]
Every part is gated on the function holding a group of a `const` scalar or structure (`HeldGroup::const_object` :14997, `holds_const_object` :15000). Arrays and literals do not set it.
- **(a) Split at a lend, `3c` :20906.** Positive identification: (i) a `reads` atom without an own amount: each lent cell against `held_cells` of its type; (ii) a `live` atom, or an `owns` atom without an own amount: `lvloc(block_of(root))` against each held `const` block's liveness. A lent address written in a global's own block (`&K.x`, `in_global_block` :14490) gets none. Not ranges, not array parts.
- **(b) Own amount for member sites, `own_param` :20886 and :21051.** A callee atom on `p->m` of the caller's own parameter place now takes `perm(..)` less one term per held group (all groups, as the other own amounts do), the liveness too.
- **(c) Loop, :32556.** A member place's value and flag snapshot subtracts the carried groups (before: plain `perm(..)`; the liveness snapshot already subtracted).

## 2. The sites (each: does a held read-only cell need it?)
| site | yes/no | evidence (`il-analyst-l-c/p/`, before = `frozen/g2a`) |
|---|---|---|
| call, `reads` cell (3b list :20760) | **yes**, built (a)/(b) | `v03 v07 v10 v03h f02 f05 f12`: exit 3 before, verified/expected after |
| call, `owns` atom (liveness) | **yes**, built | `f11 f25 f26` exit 3 before |
| call, `live` atom (liveness) | **yes**, built (a) | `f09 f31` exit 3 before |
| loop's param-place snapshot (:32556) | **yes**, built (c) | `f03c` (no lend) exit 3; the same with a `const` array held verifies on the base (`f03carr`) |
| loop's splits for assigned pointers (:33278) | already built (il-analyst-l-b) | |
| `result_splits` :25917, loaded pointer :18269, `given_result_splits` :25832 | already covered by `held_cells` | `f12 f26 f31` |
| `entry_checks` :26084 (atom-less parameter) | no: a contract cannot name a `const` object's address (refused, `f10`) | |
| `resolve_written_arrays` :30663, `written_notauto_l` :30953, `wblock_rows` :35496 | no: written places; a read-only block is never written (`f21`, `f03` pass) [I for wblock_rows] | |
| return give-back, second lend in one expression, copy, element/member as bare pointer, pointer to pointer, heap lend and `free`, `reads_range`/`owns_range` | no further site | `v03 f02 f05 f06 f17 f15 f16 f22 f23` |
| `__wf`, predicates, pure | no lend there (predicates take `owns_block` only, `f14`; a pure function takes no cell address, `f19`) | |

## 3. Self-test
`cstg_lendp_{member,call,owns,owns_call,live,loop}` each with `_wrong` and `_vacuity` (18; `selftest_cases106.inc` :1771). Silicon over the 34 new or changed cases: each as its `expect:` lines [R `sil-final.log`]. **Each positive fails at its own row with the new lines removed by hand** [R `strip/`].
**Counts changed: 5597 to 5615 lowering cases, 1792 rejection cases, 0 problems** (`check.sh` floors and `test_run_tests.py`).

## 4. Still exit 3 (fail closed; for the orchestrator)
1. `f09b`: a `live` lend by a holder to a callee that **holds the block too**. Record 0075 item 9's listed limit S3 (`cerastes_live` site). A const array held: same on the base (`f09barr`). Counsel recommends `own_live_cell` for `Live` sites too when a `const` block is held (one branch, same soundness argument, a line in 0078 item 5): **not built, yours to decide**.
2. `f33`: a `reads` lend of a pointer **from a call** to a callee that holds the block too (`r = id(p); getm(r)`). Record 0075's listed limit "a place that is not the parameter's own". Note: the array twin (`f33arr`) verifies on the base, so for this shape cells are weaker than arrays. Own amounts for any pointer are not the fix (a lend of `&k` itself would get amount 0).
3. `f30`, `f32`: `live`/`owns` lend of a pointer that is one of two call results (`r == p || r == q`): exit 3 on the base **without any const object** (`f30ng`, `f32ng`), an older limit.
4. Seen, not mine: with a `const` **array** held, `live` and `owns` lends end in exit 3 on the frozen base (`f09arr f09barr f11arr`); I found no listing of it in record 0075.

## 5. Evidence that nothing else changes [R]
- Base tests' Viper: 34516 files compared (34478 + the 38 vlibc fixtures), **0 differ** (`regen-base5.txt`, `vlibc5.txt`; the `rc=1` there is the 38 fixtures, redone from `g2-wt`).
- Base self-test files: 10994, 0 missing, **0 differ**.
- G1/G2 self-test cases that changed (16, splits only; some `expect:` line numbers moved with them, generated): `cstg_beside*`, `cstg_lend{,_wrong,_vacuity}`, `cstg_split_result*`, `cstl_beside*`, `rosg2_arg*`.
- **`const_stat_*` tests whose Viper changed: 5** (10 `.vpr`; `cs-changed.txt`): `const_stat_{scalar,struct}_loop_call`, `negative/const_stat_{scalar,struct}_loop_call_wrong`, `negative/const_stat_struct_loop_store`. Splits only. All five, both modes, verdicts as their headers [R `tm/`].
- My two files pass the pinned clang-format.

## 6. Times [R, one at a time, load average 30 to 48 from other sessions, so read pairs only]
`v03` 11.3 s (exit 3) to 11.4 s; `v07` 8.4 to 9.3; `v10` 7.2 to 8.2. Eight-`int`-leaf structure (`e8`) 10.7 (exit 3) to 12.6. The 5 changed tests: none slower (struct_loop_call 4.8 to 4.5 s). No program slows by half among those measured. The other `const_stat_struct_*` tests have unchanged Viper.

## 7. Lint (`$G/scripts/lint_viper.py` as of 16:54, not mine)
Clean on all 118 `cstg_/cstl_/rosg*` files (my 18 included), the 10 changed `const_stat` files and 12 probe files. **One refusal, `p/f31.c`'s `main`:** "rows of a read-only block's group ... with no ... branch between": the call's older liveness split (section 3 of `call_atoms`) stands between the group rows and the call. The frozen `g2a` Viper of `f31` gets the same two reports, so it is not from this change; for lint-owner.

## 8. For the orchestrator
- Record 0078 item 5's bullet on the splits for held cells should also say: the split at a call's lend, own amounts for member sites, member snapshots in a loop (all only beside a `const` scalar or structure).
- A must-fail twin whose callee KEEPS `reads(p->m)` may print exit 3 beside `permission` (record 0075's listed limit).
- Counsel: **1 call** (`counsel-il-analyst-l-c-1.md`): built its own-amount mechanism for member sites (b) and its gate for the loop (c); kept the liveness split for `live` and for `owns` without an own amount (I showed failing programs `f26`, `f31`, which it asked for); Q3 (`live` own amount) goes to you.
- Not run: `run_tests.py`, `check.sh`, `viper_mutate.py`, `native-ok`. I see `edg-backend-c` comparing regenerated Viper (`edg-backend-c/rn/ref` against `new`): if its `ref` was made before 16:40, `const_stat_*_loop_*` differences there are mine.
