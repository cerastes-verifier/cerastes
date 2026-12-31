# Counsel, report 3 (Opus): the checkpoint before the close

**Proceed after the changes** (all in documents, no code). Five questions answered; one matter goes back to you for the owner (4.1). The second round of the check is not judged. I ran only reads.
W = the worktree, S = W/build/m4.8/s3. H = S/docs/handoff-preview.md, D = S/docs/status-draft.md, by line.

## 2. Status claims that say more than their evidence (first, because these would be on record)
1. **Blocking. D "The full check": "red in three self-tests ... and in nothing else".** The first round shows two: `range_freed` (tests-1: 875 passed, 1 failed) and `order_after` (tests-2: 950 and 1). `owner_freed` is in no log of S/check/logs/first; your own run beside the check found it (state log, 12:17). Write "red in two; a third of the same kind was found beside it; parts 4 and 5 not run". The same slip is in owner-review.md (2352); questions.md 2352 has it right.
2. **Blocking. D "Tests run": contract sweep "1,206 programs at levels 1 and 2, none stopped or different".** Level 1 compared 1,149 (7 not built with contracts, 50 not linkable). Level 2 compared **537**; 619 did not build with contracts on, 608 of them because a value parameter in a postcondition must be `const` (S/sweep.log). Give the four numbers.
3. **Should fix. D "The proof": "Two rows changed 62 programs", "13 programs", "4 programs".** These are Viper files, both modes counted apart (J2's report): 62 files of 31 programs, 13 files, 4 files of 2 tests. The 139 programs are those 31 and 108 new tests of one row that another row changed, not "139 that two rows changed" (also under "Tests run").
4. **Should fix. "No row of any rule is missing".** J2 states the limit: a rule that the join fails to apply to ANOTHER row's program cannot be seen this way. Add it, and "self-test `.vpr` files were not run through Silicon before the check": that is where the red came from.
5. **Should fix. Acceptance, "the Memory page complete ... read whole by two auditors but for lines 1 to 105 and 1692 to 1900".** Audit D read the page in part (its "Not reached"); D2 read it but for those lines, taking them for D's. D names "Comparing pointers" (58) and "Pointer arithmetic" (1691), but not lines 1 to 57, so **no report shows that lines 1 to 57 were read**. Read them (57 lines), then write "read whole between two auditors".
   "Every limit names its way out or its home" is false for memory.adoc 2752 to 2754 (two results, one given away: exit 3, no way out, no home; Audit D S5 had none to offer). Say "but for", or add the home.
6. **Should fix. Audit J: "in 343 programs".** 214 reached Silicon, 129 were refused by the front end. Not tried: predicate instances and list walks in loops beside the other rows, calls through function pointers there, the long tier.
7. **Note. `mutate.py`:** the sum is right, "judged" is not: the 12,722 hold 1,490 that did not compile, 79 tool failures and 14 undecided. "None is a wrong program" covers the 1,487 that ran; the draft says so, keep it.
8. **Note. "17 false sentences ... ten older":** the reports show nine as false on the base (F1, F2, F4 to F8, B3, B6); F9 and F10 were not run there.
9. **Note.** `.._dfree.c` reads as `owning_field_loop_taken_data_dfree.c`; the test that ran is `owning_field_loop_taken_dfree.c`. The texts beyond A7 are four, not three (`call_without_contract` too; report 1).

Confirmed: 95,825 and 1,157 of 1,754; 21,289 files, 366 classes, 4,140 tests; 490 results with the rerun 12 of 12; 62 end-to-end results and three programs; Commit T's 255 and 208 of 7,713; 23 of 23. No `expect:` line of an existing C or C++ test changed after the merges; over the whole branch one went, the plan's flip (`ptr_arith_order_two_objects.c`, 2201). No Claude trailer in main..m4.8.

## 1. The handoff, read cold
First steps that are plain: S24, S22, S23, the C++ library row's session 5, A1 (its command stands in ma.md section 6). Not plain:
1. **Should fix. M5 has no bullet.** H 38 says "then M5" and stops; the only pointer hides in the C++ library bullet. Add: "M5: begins with a planning session, M5.0 Type traits first (plan.md, 'Before M5'; notes/m5.md; m5b.md, 'Owed by M5')".
2. **Should fix. S10** does not say that nothing about its method or who runs the agent is designed (s10.md, "From handoff §4.3"), nor which commit: "the commit of §1", but §1 has only `<LASTCODE>`. Put one hash in §1, D's `<COMMIT>` and here.
3. **Should fix. H section 5, the paragraph "`internal/notes/m8.md` (...), `s14.md`, ... `m4.5f3.md`."** is a list without a verb, and **`s12.md` does not exist**.
   Two pointers in section 5 name the wrong place, because "the last section" has moved: the macOS messages are in side-sessions.md, "macOS on GitHub, read on 2026-12-28" (line 167); the `const` local's late freeze is in s9.md, in the S15 sections (448 to 485), not in the last one. Cite headings.
4. **Should fix. H 2.9:** `m5b-keep-written` is no branch and no worktree any more. The AGENTS.md sentence is wrong: see 4.2.
5. **Should fix. questions.md 2352 cites `internal/pending/m4.8/s3/counsel-report-2.md`, not in the tree.** Copy counsel 2 and 3, il-analyst-X, M2 and M3 into `reports/` and correct the path.
6. **Note, not understandable without history:** "all fail closed but the two bullets above" (last bullet of section 5: the two directly above are fail closed; name them); "finish alone in 157 s and 219 s: §3" (section 4, Tests: §3 no longer has it); "the holes of record 0076 item 8 from question 832 on, 841 the last"; the bare question ranges in the S10 bullet: say in three words what each is.
7. **Note. plan_edit.py** (simulated in memory; it applies, plan.md 42.8 KB): it says "new rows S22, S23 and S24", but S22 is there already; the row 9 it moves to done.md still says "2 used" and nothing says that M4.8 closed with 3.

Checked by script or by eye: the other commits and paths named in H and D exist, and so do the note headings of sections 2 and 3 (EDG, Silicon and vlibc pins are of other repositories, not checked). The five row branches are ancestors of m4.8. `s15-part-p` is not one, but its content landed as `76ce1aea34`, so its deletion is right.

## 3. The plan's section 6 and section 8
Every item is done or stated as not done, except:
1. **Should fix. Step 5 asks `s10.md` for "what no audit reached".** It has one sentence that points to the records. Add J's "Not tried", D2's "Not reached" (annotations.adoc 31 to 128, 270 to 808, 2364 to the end; Audit D read parts of that page) and the 129 programs above.
2. **Note. Section 8's "an unlisted note fails in `run_tests.py`"** is in no end-to-end line: say that the harness's self-tests hold it.
3. **Note. Step 4 is not whole:** 14 `undecided` mask mutants and 63 unmeasured doc mutants are owed (s22.md has them; D does not).

## 4. What the owner must know
1. **Not fail-closed; back to you, for the owner: `!(p <= q)` over two null pointers.** It was never asked: owner-review.md calls it "not a question yet", and H section 8 says "None is open". Your rules send an unsound matter to him at once. Ask it as **2354**, in section 8. Facts: a false annotation is proved; older than all rows; the code form is an error; on the Memory page. (a) S23 closes it, by asking in every annotation's ordering that neither pointer is null; programs that verify today may then fail (recommended; fail closed once built, a known gap until then). (b) it stays a stated gap. It need not hold the close.
   In D, move it up: it stands after the deviations. One line under "Outcome", one in H section 2.
2. **AGENTS.md and .codex/ are untracked in the main checkout and in 13 worktrees** (all but `ci`, `joined`, `mutate-locals`), not in two or three. Say so, and that a worktree with them needs `git worktree remove --force`.
3. **The stopped container `cerastes-m4.8-mut` and its 2.5 GB lane** are in no owner step, only behind `<MACHINES>` and `<CLEANUP>`. If you leave it, give him the command in H section 2; nobody needs its results (s22.md).
4. The dead pointer beside a quantifier is stated well (H section 5, D), under his 2235 (b). 2350 to 2353 are there; 2352 names the expected error taken away.
5. For `<CLEANUP>`: 13 detached worktrees under W/build/m4.8 (s1/base-wt; s3: check/wt, join-wt, eight side-*-wt, t-wt, t2-wt) and the ref `refs/tmp/m4.8-s3-q1`. Remove them before anyone removes W.

## 5. Budgets
D: 41 lines, 8.7 KB, seven open places: about 1.2 KB left, and the corrections above need some of it. H: 187 lines, 35.0 KB, seven open places: 5 KB left.
Cut first in D: "Surprises" (process.md has all of it), then the inverse-tool detail of "The proof", then the S21 sentence of "End to end". Cut first in H: in section 4, the old computer's history and the box's load history (its two largest bullets, about 2 KB, to process.md); then section 5's CI bullet. Do not cut section 5's "not fail-closed" bullets or section 2.

## Checked
The drafts, plan sections 6 and 8, the state log; reports J2, D, D2, J, T, T2, X, M2, M3, lint-owner 2, counsel 1 and 2; the first round's logs; sweep, end-to-end and rerun output; git for commits, branches, worktrees, `expect:` lines.
From the brief or the log, unverified: everything on clang4, the state of GitHub, Audits Q and L in full.
## Needs
The second round's result; whether Audit D read memory.adoc 1 to 57 (or read them now).
