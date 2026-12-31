# edg-backend-J2, report 1 (items 1-3 and 5 of part C; item 4 running)

**Verdict: the join holds.** For every program two rows met in, the joined Viper is each row's own text plus exactly the other row's change.
Nothing of a row's rule is missing in any compared file. Nothing needs a repair. Tree proved: join1 = 442d031b66. No Silicon outcome yet.

Trees (all side builds ALL, rc=0): base 6a648313a2, m48, s15, s19, s20, s21, cxx, mainff, join1. S/sides.log.
join1 vpr: 42530 files. Equal to their one owner: base 29854, m48 750, s15 105, s19 10052, s20 578, s21 446, cxx 282. Not so: 503 (vpr and map counted apart).

## cxx against mainff (item 2)
No Viper of an existing program differs: vpr 282 new, 0 changed, 0 gone (S/proof/cxx-vpr.txt); self-test files identical (12402);
refusal texts 104 new, 1 changed (reject_array_bound_operand_library_class_wrong), 3 gone (cxx-rej.txt), all cxx's own. join1 = cxx's text on all 282.

## Where rows met (item 3), all explained by the inverse tools (order: unorder, unlive, unkeep, unname, unowned)
Programs (both modes counted apart), S/proof/meet-vpr.txt, meet-st.txt:
- vpr, two rows changed an existing program: s19+s20 38, s19+s21 24.
- vpr, one row's new program changed by others: m48's by s19 90, by s20 6; s15's by s19 10, s20 21, both 6; s19's by m48 2 (+13 below); s20's by s19 8; s21's by s19 56.
- self-test: m48+s19 3, s19+s20 4, s19+s21 8 changed by both; s15's by s19 2, s20 4; s20's by s19 3; s21's by s19 15.
No two rows gave one file the same changed text.

## Left over, one line each (no tool widened)
1. 13 vpr, new S19 tests `loop_pointer_*` (M4.8 x S19): S19's GUARDED pointer comparison gets M4.8's `lvloc` test and C's order; unorder.py refuses a guarded row
   (`assert G ==> (test)`). Checked by S/proof/guarded_order.py: each row paired with its value of the same operands, and unorder's line inverse gives S19's text AND map exactly.
2. 4 vpr, negative/const_mem_loop_owns_{local,param}.c (S15 x S20): S15 deleted these (now positive tests), S20 changed their Viper on its side; join1 keeps the deletion.
3. 1 refusal text, build_check_switch_redefined: the message names cerastes.h line 402, was 398 (S19 adds 4 lines to cerastes.h; cxx x S19).
4. 3 refusal texts absent in join1: cxx's deletions (cerastes.h x nothing).
self-test files: no residue at all.

## Missing rows of a row's rule: looked, none
- For every program with another row's change, removing ALL OTHER rows' changes from the joined text gives the owner's text and map EXACTLY, for EACH owner
  (not only the base): so every line of each row's own tree stands in join1 (S/proof/classify.py; class-vpr.tsv, class-st.tsv). The 13 of item 1 likewise.
- Independently, without inverse tools (S/proof/counts.py): per program the numbers of assert/invariant/requires/ensures/assume/inhale/exhale/fold/unfold lines and their
  `&&`, `==>`. Two owners: join - base = sum of each side - base, everywhere. One owner: no count lower than the owner's, but 32 programs with fewer `&&` in invariants,
  each equal to the number of S20's widened guards (`(none < kv) && (kv < write)` -> `kv > none`; S/proof/widen.py): S20's rule on S15's and M4.8's new tests.
- Cannot be seen by this: a rule that the join fails to apply to ANOTHER row's program (no tree has that text). Each row's own programs are exact.

## Item 5
DRIVER_SELFTEST_MIN = 6289 (W/scripts/test_run_tests.py, comment updated; uncommitted). Measured with drivers relinked in S/proof/variant from join1's objects with
a shorter table: libc++ alone 6289 (macOS; on Linux one of them fails by design, the default-row check), libstdc++ + libc++ 6299, this machine's four rows 6319.
A row: 6 checks + 1 per directory; each libstdc++ row +1 per libc++ row. Binaries removed.

## Item 4: running, detached (read the last line `rc=`)
- Silicon: 139 programs (31 changed by two rows, 108 new tests of one row changed by others; 3 of them in doc/; the 13 are inside), S/proof/run-list.txt,
  in S/side-join1-wt (join1's own tests and frozen binary; none of these tests changed in W since 442d031b66), `run_tests.py -j 12` under MEM_ONE=16G memrun.
  Log S/proof/item4/silicon.log. Started about 07:30 UTC. Self-test .vpr files are not run.
- Viper lint over join1's whole regeneration: `lint_viper.py -j 8` (directory mode, one process pool and one token JVM, not shards): S/proof/item4/lint.log.
- order.py over all 21265 .vpr of join1: DONE, rc=0, no finding (S/proof/item4/order.log).
To stop: S/tools/stopours.sh --match S/side-join1-wt (first with -n) / --match lint_viper.
No counsel call. My only edit in W: scripts/test_run_tests.py.
