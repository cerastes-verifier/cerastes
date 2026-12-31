# Audit R, third read: r4 to r5 (record 0087 item 7), src only

**Verdict: PASS. Blocking list: empty.** No false claim verified on r5, no row is lost, B1 is gone, no right program found that r5 loses. One should-fix (a test).
Programs progs/, logs logs/<name>.<std>.<build>.{log,local}. "Killed by a signal" on the lane is out of memory: not measured.

## 1. Marking more atoms
- **Only the order changes.** 569 programs (rounds 1 and 2, the analyst's, the tests, 72 of mine) emitted on r4 and r5: 512 are identical, 57 hold the same lines in another order (numbers normalized): no ghost, split, entry, pair, back-edge or leak row is lost. Regeneration: 0 common files differ; refusals: 0 of 7534.
- **Order.** defuse.py (a ghost read before its first assignment): 0 on r5, over the 20157 regenerated files and the 569; on r4 it finds the B1 programs (control). stale.py (a temporary that reads `lpb_`/`lob_` before their back-edge update): 0.
- By reading: a marked atom waits only behind an unmerged site with places (39290); closures behind it wait too (39312); the rows stay in site order.
- Forms: a plain, a structure, a merged owner's or a chained atom behind (g1, g2, g3, l2, l3); an atom in front that a later one reads (g5, l5); two moved sites (g6); F5 with item 7 (c01_*, g7); nested (a12; x2 emitted only); `break`, `goto` (l9). The wrong ones that were measured are exit 1, but g5_tfreed: exit 3 on base, r4 and r5, at the same line (round 1's N1).

## 2. B1
| Program | base | r4 | r5 |
|---|---|---|---|
| d02_st_val_ok, d02_st_ok, d07_glob_ok | verified | exit 3 | verified |
| d05_st_body_ok | verified | not measured | verified |
| d04_plain_st_ok | verified | verified | verified |
| d01_int_freed, a17_copy_t_freed | exit 1 | exit 3 | exit 1, mapped, no exit 3 |

(base and r4: audit R3's runs.) d03_alias_st_ok (`*pw`): base and r5 verified. d02_st_freed, d03_alias_st_freed: exit 1.

## 3. Lost right programs: none found
l2_ok, l2_chain_ok, l5_ok, l9_break_ok, d01_int_ok: verified on base, r4, r5. l3_ok: r4, r5 (base not measured). g2_chain_ok, g3_ok, g5_ok: r5 only. d01_int_val_ok, d03_alias_int_ok, a17_copy_t_ok: exit 1 on all three.

## 4. Earlier false claims with a moved site
46 chosen, 39 measured on r5: all exit 1.

## 5. Anything else in src
No: two self-test cases and comments. No inhale, assume or axiom.

## Should fix
**B1's right program has no test that fails without the repair.** `siteread_chain_ok` verifies with r4's marking too (il-analyst-R2/silm_chain_ok.log, though its Viper reads `epb_1__0` unassigned at line 258); only `siteread_chain_freed` kills it, and no file in tests/ has the form. Add d02_st_val_ok (about 2 min here, so tests/long).
Note: the comment at lower.cpp:7464 names one of the two functions that fill `moved_before_`.

## Not run
C++20 (all mine C23). Not measured: g6_ok, g6_freed, g7_two_*, l3_chain_ok (600 s on r5 and base), l5_repoint, x2_*, x4, the right nested programs, d05_st_body_late, a08_ppp_freed, four a13_*, b04_neither_freed. g1, g4, g6_plain, g7 (single), g8, most g9: Viper equal to r4's, not verified. No self-test, mutants, lint or run_tests by me.
