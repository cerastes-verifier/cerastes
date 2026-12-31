# Counsel 2: before the tool's commit

**Proceed after the changes.** Two short runs and four text corrections; no finding in src, which equals refs/tmp/s21-s2-r5. Five questions answered, none sent back.

## Findings
**Blocking (evidence)**
1. **Seven tests have no passing run on disk with their present expectation.** T8's report says all pass on r4, but `test-mutator-T8/runs/r4-r4a`, `-r4b`, `-r4c` are empty directories. The last results on disk are failures (il-analyst-R2/runs/r4-r4/out): `held_twice` failed both modes (L18 expected, L35 got), `dangling_{global,owner,owner_f5,owner_two_clauses}.c` failed C++20 and passed C23. The new lines match those logs, but `held_twice` and the two `dangling_*_cpp.cpp` were never shown green.
   `guard_alias{,_freed}` and `two_owners_alias{,_freed}` pass on r4 in their final text (local2.log, 23:05), but were edited at 23:02, after r5's regeneration. S/orch/cmp.py does not cover them (only in r5).
   **Do:** one harness run on r5 of these 11 files and T8's new pair, both modes. If the lane still has the three result files, only the alias tests and the new pair.
2. **The inverse tool was not run on r5.** Plan §2 asks that each of the 12 `written_atom_member*` files be given back to the base's text. The only run is r1 (lint-owner-L7/unlive-tree.log: 6 restored, 0 failed); the row's text in the maps changed in r4. `S/orch/unlive.py` is there without output. **Do:** run it on r5/vpr and on r5/st, keep the output.

**Blocking (text that is false for a user; the fix is one sentence each)**
3. **memory.adoc:2849-2856.** It says a permission may read "the objects and arrays the loop holds by itself", and limits `owns`/`reads`/`live` only for what "only an `owns_block` gives". They cannot read an owner's cells either, though the loop holds that owner by itself: your pin `written_owns_false_alarm` is that case (`w->n` before `owns(*q)`, no `owns_block` written). Add: "nor an object held through an owning pointer whose address is taken, or a global one".
4. **Record item 7, "What is lost", and m8.md:** for `live` a way out exists "where the loop holds the block by itself". `z03_adr_live` and `z03_adr_guardlive` refute it: `w` is an address-taken owner that the loop holds by itself, no `owns_block` is written, base verified, r2 exit 1. True is: only for a plain local whose address is not taken (`z02_auto_live`).

**Should fix, same commit**
5. Record header: "Being built (session 2): item 4" is out of date, and item 7 is not named as built. "Amends" omits item 7's 0040 item 5, 0045 item 12, 0054 item 4.
6. Records 0040, 0045 and 0054 carry dated "amended by" lines at their end; none names 0087 (0054: items 4 and 6).
7. Record, "Tests": "Every wrong twin runs in C23 and in C++20" is false for the four `dangling_*.c` (c-only). Two have a `.cpp` twin; `_f5` and `_two_clauses` have none of their own.
8. Page: where `&w` is taken, `owns_block(w->peek)` of a member that is not `owning` is refused (T7, point 1); `(*pw)->peek` works (`peek_alias`). "Write an `owns_block` there too" leads into that refusal. One clause.

**Notes**
9. check.cpp:8504 (the refusal beside the site) and the helpers at 2966 are outside S21's column (11624 to 11639), and the state log has no message for them. No live branch edits those lines (I compared six; nearest: s19 at 8562). No stop; name them in notes/s21.md.
10. Commit by explicit path: AGENTS.md and .codex/ stay out. The message gets no Claude trailer or session line (CLAUDE.md), whatever the harness suggests.
11. r5's Viper lint was still empty when I looked (st: 6256 clean). It is owed before the lint's commit, with the two whole suites; lint-owner-L7's third report, which the brief names, is not there. The mutation lane may follow the commit (§7).

## Questions
1. **Fails closed.** Settled: all evidence is there but findings 1 and 2. Seen on disk: audits P, R, R3, R4 (last blocking list empty); regeneration 20157 of 20157; refusals 7534 runs, 0 mismatches; self-test 6256 and 2021, 0 problems; F5's 39 lane tests, `second.c` and 10 refusals pass on r4; docs built after the page's last edit; no existing test, `expect:` line or golden changed; no `inhale`, `assume` or axiom added in src/vir or src/viper.
2. Findings 3 to 8. Items 2 and 4 and encoding.md's two sections match the code as I read it.
3. **Fails closed.** Settled: accepted under 2314 (a); the classes are complete by the audits' base-verified programs, after finding 4. Pins: `order`, `order_iteration`, `written_owns`, `owns_after_block`, `live_after_block`. `reads` and `live` behind an owner have none; same mechanism, name them in m8.md. A read through a plain copy (`u = w`, a11_copy_first_ok) is no further class by reading; it was never run.
4. **Not measured, so no claim either way; it does not hold the commit.** Right, with this wording: `a03_chg_dangle` is a false claim (`r` is freed), and in the other two the changed alias leaves `q`'s block unclaimed; so "no false claim verifies" must say "of those measured". For `a03_chg_dangle` I checked r5's emitted Viper: the ownership, pair and read rows of `(*pw)->peek` stand at the end of the body too (.vpr lines 791 to 941). `b04_neither_chg` I did not check. If one ever verifies, that is the owner's at once.
5. **No soundness content.** Settled: one commit. F5 alone (f5a) lets Audit P's six false claims verify, so a commit with F5 and without item 7 would be an unsound state in the history. Item 7 first would need a build that nobody proved.

## Checked
The sources above and the src diff. **From the brief or reports, unverified:** the headers check and the contracts sweeps (reported clean, no log found), format, the audits' runs.
## Needs
The two runs of findings 1 and 2. If either differs from what is expected, come back before the commit.
