# counsel, batch 2 (S10 session 1, before the close): proceed after the changes. Q1, Q2, Q4 answered; Q3 is the owner's (text below), with two more questions for him

FL = `internal/notes/s10-fixes.md`, B = `internal/cerastes_bugs/`, E = `internal/pending/s10/eval/`.

## Q1. The list against the bug files and the evidence (no soundness content in the answer; the findings are unsound)
All 18 files are in the list and the kinds agree: 15 unsound (0010 by the letter), 2 fail closed (0004, 0006), 1 wrong message (0003). To change:

1. **Blocking. Three verified programs are in no bug file and not in FL:** CH2O's `j089b`, `j089c`, `j004c` (`corpus/table.md` 389, 390, 123: "VERIFIED AND WRONG"; `F-corpus-02.claim.md`). `corpus/confirm.md`: undefined "at most by the letter; nothing found acts on them".
   Add to FL, "Without a bug file": "W3 by the letter, no run: `static struct s a;` before `struct s` is complete (`j089b`), `static int a[2]; static int a[];` (`j089c`, doubtful), a function named `_main` (`j004c`)". If you call them on record instead, name the entry.
2. **Blocking. 0013's class (FL 14) is not plainly F-row.** Form (1) is what record 0026 item 2 says to emit: step 2's base sets are "sound" because a smaller set only asserts earlier. That is false for a `lifetime` row (`E/R2/confirm-a.md`, F-R2-01), so the rule text is wrong, and plan §3.7 makes that F-rule.
   Write: "form (1) F-rule (0026 item 2), question 2419; form (2) F-row (0032 item 6)". Fail-closed default: a `lifetime` row never takes a base set; where the exact sets are no chain, `unsequenced_calls`. That may refuse verified tests, so it is measured first. Add "0026 item 2" to B/0013 line 6.
3. **Should fix. Holder of part 12 (FL 22):** `src/driver/report.cpp` is edg-backend's (plan §2), not il-analyst-2's. Write "il-analyst; edg-backend for `report.cpp`".
4. **Should fix. Records cited.** FL 12: 0011 and 0012 rest on 0039 items 3 and 4; 0045 item 6 covers loaded places only and is the text to widen. FL 14: for 0015 cite 0028 item 12 (any two unsequenced accesses); 0039 item 3's list of pairs leaves this form out and is the text to amend. The same in B/0015 line 6, which has 0028 item 13 (calls).
   FL 15: lists are 0063 item 12 and 0043 item 6, not 0044 item 5; I found no record item for the refusal on a structure copy (`encode.cpp` 57366), so it needs one. FL 17: add 0043 item 5. FL 11: 0015 item 1's premise ("each sets EDG's flag .. which is what cerastes reads") is false for a typedef: amend it.
5. **Should fix. "`first_effect` and its ten callers" (FL 15, B/0016 line 74).** Lines 6406, 6615, 6804, 6929 and 58311 call `list_element_has_effect` (45942). `first_effect` is also called at 45882, 46383, 59735, 60772, 60778, 60836, 60849, 60896 and 62787 (comma, discard and condition rules). A change inside it can move refusals there, and so `expect:` lines. Write "ten sites; the other callers must keep today's answer, or be measured".
6. **Should fix. B/0007 line 42 claims too much:** "Each program was run by the finder .. also ran them on bootstrap's own binary". The finder had F-A6-01 and -02 only; the rest are the auditor's, and `n07` and `n23` were not run on bootstrap's build (`E/A6/confirm.md`, part 2).
7. **Notes.** B/0012 line 9: "or `||`" was not run (`?:` and `&&` were): say "by reading". B/0018 line 43: `m8.c` has its W1 "as C" only. B/0013, 0015 and 0016's list have W3 parts: give FL a witness column (0015: W3; 0013 form 2: W3, C23; 0016's list: W3, C23).
8. **Missing small lines for "Without a bug file":**
   - F-tool (bench): `attack.py` prints a witness for a callee without a body and for an array literal's C++ reading (`E/R2/ledger.md`, last lines); `gen.py`'s `impl` form is wrong and its runner counts any error as success (`E/A6/confirm.md`).
   - Wrong message, 0014's cause: `(c ? &s : NULL)->y` read is `permission` (`E/A1/ledger.md`); `(..)->a` is `out-of-bounds` with an empty name (R2a, m08, m09).
   - Status 3 on wrong programs, 0013's cause: `h02_step2_read.c`, c10 to c12.
   - Possible false alarm `r1_invariant.c` (in B/0004, not settled); right program refused with `leak`, `h1b` (`E/A5/confirm.md`): on record or not?
   - Page `verifying.adoc` 2376 ("`[[noreturn]]` on a function of your own has no such difference") is refuted by 0018.
9. **Keepers (FL 76): 44 are named, the plan allows 40 in all.** About 11 of them report at another line than the fault (`corpus-report-1.md`): "by the right error" is a judgement. Choose, or say that session 2 does.

## Q2. Cut, order, riskiest (settled; no soundness content, every part is still built)
The plan's rule is one part a cause. Test used: does one change close both files?
- **0011 and 0012: two parts.** R2a: "F-R2-07's fix does not close it", and B/0012 says so itself. **0013 and 0015: two parts.** R2b: "NOT one cause"; also not "one function" (FL 14): 27100 is the comma's lowering, 8805 `ptr_use`, 21106 `order_rel`. 0013's two forms stay together (both auditors).
- **Keep as they are:** 0017 with 0018 (one check in cerastes, read and not tried) and 0007 with 0008 (one measurement on the host). In the part of 0001 to 0003 say that 0003's `main(void)` is a second cause, which a rule over warnings does not reach.
- **Order, 14 parts:** 1 0018+0017; 2 0011; 3 0012; 4 0005; 5 0013; 6 0016; 7 0001 to 0003; 8 0014; 9 0015 (W3 only); 10 0007+0008; 11 0009; 12 0010; 13 0006; 14 0004. Renumber FL 24 to 29 with it.
- **Riskiest: 0012, now part 3.** It changes what a call's record holds (place, count, guard) for every call, and a wrong comparison is silent. 0011 gets its Opus round first; the Fable audit then reads 0012 with 0011 in the tree.
- **Two traps for session 2, to write into FL 3 to 5.** Parts 10 and 11 need a Mac: on the Linux workstation 0007 to 0009 do not show, which is not "fixed". 0002's label is `_strlen` on macOS and must be `strlen` on Linux, or it looks closed there.

## Q3. The owner's. (a) is the right direction; the draft is not yet answerable without the files
- **Against (c):** it closes M4 with known wrong verifications on macOS, in ordinary code (the deployment target, W1 in 8 of 8 builds). `plan.md`, M4's acceptance: M4 closes with S10's fixes; B/README: an unsound bug blocks.
- **(b) is sound too:** it defers only status 3. So say what it costs: 0006 hits right programs that use the invariant the Memory page recommends.
- **Three defects of the draft:** it names parts by number; it hides the generator inside (a); "every platform" for parts 1 to 7 is by reading only.

**2418, text to send:** "The evaluation found 18 bugs. 15 let a wrong program verify: 11 by reading on every platform, 3 on macOS only, 1 in a contract only (2416). 2 end in status 3 (fail closed), 1 verifies a text that is no valid program. That is 14 fixes; the plan has 1 (2) sessions, I estimate 3 (4). Which must land before M4 closes?
(a) *Recommended:* all 14, unsound first; the two status-3 fixes come last and may go to M8 if the sessions run out. (b) The 12 others; the two status-3 bugs go to M8 now. Nothing unsound stays open. (c) Only those not limited to macOS; the macOS fixes become a row beside M5. **Unsound:** M4 then closes while a Mac build can differ from what was verified.
The sizes on macOS and `p != q` also wait for 2417 and 2416. The macOS fixes need a Mac."
**2419, his too (0013 form (1); unsound today, W1; record 0026 item 2 has to change):** (a) *recommended:* a `lifetime` row always takes the exact set; where that gives no chain, the expression is refused (`unsequenced_calls`). (b) Refuse every expression that needs base sets and holds a call that can end an object: simpler, refuses more right programs. (c) Leave it: unsound. For (a) and (b) the number of verified tests that would be refused is measured before code lands.
**2420, the generator, a question of its own** (it adds runs, and plan §6 allows no others): "Should the fix session build a generator of expressions whose oracle tries every order that C allows?" Recommend yes, and **before** the sequencing fixes are designed, so that they cover what it finds; no soundness risk either way, but without it nothing shows that the class is closed.
*Trap:* the oracle cannot be the compilers. Every one tried stores `x++` at once and runs lists left to right, so 0015 and 0016's list never showed in a run. It must enumerate the orders itself; the formalizations lane has this as unit U14, which names CH2O's rule and Cerberus, a tool that reports unsequenced races (`internal/notes/formalizations.md` 74).

## Q4. What the status entry must say plainly
1. **"Held" means that no tried program broke it, not that it is shown.** Several held lines rested on programs that tested nothing, until an auditor replaced them (A5 H08; A6 `sw10`, `go04`; A2 rows 6 and 11). R2 refuted 10 of 20 lines in a field where A1 had held lines.
2. **Who found what:** evaluators 10 files (0005, 0007 to 0009, 0011, 0013 to 0017), the corpus lane 3 (0001, 0003, 0004), the confirming auditors 5 (0002, 0006, 0010, 0012, 0018), and half of 0016 and the deployment target in 0007.
3. **17 refuted lines are not 17 bugs:** R2's ten are six causes and F-R2-06 (no finding); one of R1's is by design (F-R1-01).
4. **Replace FL 27 and 28.** "Seven of the eight areas' rows that end in a permission held in every program" has no count behind it, and "each reader found one more" is wrong (A1 one, R2 six, its auditors two). Write: "No wrong program was found through a missing permission row. A1 found one cause among the rows that only cerastes decides, R2 six more, R2's two auditors one each."
5. **What M4 will close on was not evaluated:** the target is `16b59a7724`; S23, the C++ library row's later sessions and the fixes themselves come after it, and no Mythos call is left.
6. **`main` has these bugs today** (its last code commit is the target), and no published page names them but for the classes already stated. Put it in the handoff's §5, unsound first.
7. **Nothing ran on x86-64 Linux.** The commit messages of `968d7b30c` and `94d01db20` say "on every platform": by reading.
8. **Not reached, missing in FL 46:** A6's H24 (the gate at `lower.cpp` 1040; counsel gave it to R2, whose ledger has no such line); leak, overflow and flag rows in R2; 12 of the 25 not-reached lines; macro values in C++20; the strict flags in C++20 over `.c` files.
9. **Deviations missing from your list (1 to 7):** the confirmations ran both steps in one turn for the areas (plan §3.5 resumes the instance; you note it under 6); several auditors ran 70 to 140 programs, not 40; Safe C has 400 files, not 605; the frozen build used a shim for `bootstrap.sh`.
10. **The draft's A6 row is old:** 349,333 tokens, not 341,128; held 28 (3 in part). Your sum 2,550,017 is right.
11. **Cleanup:** the watchdog (pid 24754, parent 24749) still runs: end it through its own task. Pid 44800, which R2b left, is gone.

## Checked
Read: the brief, FL, all 18 files and the index, all ten confirmations, plan §1 to §4, §6, §7, the state log, the status draft, the totals of the ledgers of A1, A5, A6, R1 and R2, records 0011, 0015, 0020, 0026, 0028, 0032, 0039, 0043 to 0045, 0047, 0063 at the items named, and `lower.cpp`, `encode.cpp`, `report.cpp`, `verify_main.cpp` at most of the lines named. FL's totals table adds up (276, 231, 17, 3, 25; 13 run later).
`src`, `include`, `scripts`, `third_party` do not differ from `16b59a7724`.
Not verified: every run and witness, the EDG line numbers, the clause numbers, the session estimate, `corpus-report-1.md`'s count of 11.

## Needs
- 2416 and 2417 stand in neither `internal/questions.md` nor the handoff's §8 yet (`grep -rn 2416 internal`): the close must write both in full, with 2418 to 2420.
- For item 8: whether `h1b` and `r1_invariant.c` are on record (`grep` in `m8.md`, `s14.md`).
