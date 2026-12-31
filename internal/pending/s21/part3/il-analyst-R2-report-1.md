# il-analyst-R2: r4 and r5

**Outcome.** r5 (ref refs/tmp/s21-s2-r5 d4348c4df1, frozen S/frozen/r5) is built as a candidate and every must-hold passes. r4 (9ced5012fc) passed its own, but has audit B1. The tree's src equals r5.

## r4 = r3 + (src: lower.cpp, selftest_cases123.inc only)
S1 (`wait_for_owner` in both order functions), S2 text, S3 ("item 7", `resolve_written`'s comment back), pair `siteread_behind_*` (mutant gives an unmapped error), item 5 (a member read through a loaded pointer counts for every global or address-taken owner of that type). Item 5 meets all its conditions.

## r5 = r4 + B1 repair
`wait_for_owner` marks every user's atom behind the moved site; test and `o` parameter dropped; comment corrected. Pair `siteread_chain_*` (with r4's marking the freed case adds 2 internal invariant errors at 539).

| Program (r5) | base | r5 |
|---|---|---|
| d02_st_val_ok (c23, c++20), d02_st_ok, d07_glob_ok, d05_st_body_ok, d04_plain_st_ok | verified | verified (local) |
| d01_int_freed (c23, c++20) | exit 1 | permission :28 |
| a17_copy_t_freed | exit 1 | permission :29 + leak :38 |
| e02 (c23, c++20), e10, e15, s06, e04, e12 | see audit R | exit 1, mapped, no exit 3 |
| e02_ok, e11_null_ok, g4_true, h1, k1, k3_block_pvdata, adr_w_true, glob, leaf, ptr_ok, d_guard_alias, loop_atom_read_peek_alias (c23, c++20) | | verified |

Of 220 probes' Viper (mine, R1's, R's S1 set, R3's), only 14 auditor-R3 programs differ r4->r5. So r4's other outcomes hold: Audit P's 13 false claims `permission` (k3r, k3m now by the pair row), R1's x/ as expected, two owners one alias: right verifies (c23, c++20, second owner), wrong `permission`. Base takes 357 s on the right two-owner program too.

## Proofs
| | r4 | r5 |
|---|---|---|
| self-test | 6254, 0 problems | 6256, 0 problems |
| format --check | clean | clean |
| regen vs b1 | 12 `written_atom_member*`, + 372 new | the same 12, + 384 new |
| refusals vs base | changed 0, texts differ 0, 18 new | the same |

- **r3 vs r4 Viper** (r2's regen, same binary as r3): only 6 `written_atom_member*.vpr.map` (S2's suffix). Of the new tests, 10 .vpr differ: item 5: alias_after, held_twice, peek_alias, peek_alias_freed; S1: dangling_global, dangling_owner, _f5, _two_clauses, null_owner, two_atom_owner.
- **r4 vs r5:** 0 common files differ. Only r4: the c++20 .vpr of the 4 dangling tests (now c23 only); only r5: 20 files of others' new tests.

## Lane tests on r4 (T7's r4.list)
All 53 `loop_atom_read_*`: 48 pass, 5 fail on the line only, all `permission`: 4 dangling_* in c++20 (C++ puts the loop at its first invariant line), held_twice L35 not L18 (item 5: the alias atom is now framed, so the pair row catches it at the end of the body; r2 gave L18). The tests were edited since (r5 snapshot). I stopped the rest after 57 of 103; their Viper equals r2's.

## Not run
On r5: the new or edited tests (guard_alias, two_owners_alias*, *_cpp) through run_tests; lane_tests. Anywhere: check.sh, mutants, lint.

## Open
- Record 0087 item 7 and memory.adoc: check that `(*pw)->peek` is no longer named as lost for `owns_block`, and that the order rule names the pointer form and "every atom behind".
- Lane: heavy runs were OOM-killed in the 40 GB container beside the harness run (not measured; rerun locally, above).

No counsel call. Logs: S/il-analyst-R2/.
