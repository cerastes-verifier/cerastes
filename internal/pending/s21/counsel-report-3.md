# Counsel report 3, S21 session 1: before the close

**Checkpoint: proceed after the changes.** The code side is in order. Blocking before the close commit and before S is deleted: Q2 item 1 (2310 names too narrow a class) and Q3 items 1 to 3 (files that exist only under S or in a ref). Q1 to Q4 answered; 2310 stays the owner's. No build, test or verifier run by me.
W, S as in the brief; P = W/internal/pending/s21.

## Q1. Mostly true; the counts agree with the log. Change these (none blocking alone)
1. **Untrue, "four flips".** Plan §5 has three flips (F3 two, F4 one; "Commit 3: none"); there are four *pins*. Write "three" in status-draft.md:8 ("two of the row's three flips"), handoff.md:190 and questions.md:5038 ("one of the plan's three flips").
2. **Untrue, "three of the row's internal errors are gone"** (status-draft.md:1; plan.md:141). The row's three were E4, E21 and E9; E9 stays. Write: "two of the row's three internal errors are gone (E4, E21), and one that an audit found (two literals that may be one object, at a loop)". plan.md: "E4 and E21 are gone, E9 is M8's".
3. **Misleading, the global move** (status-draft.md:5; m8.md:1299). Its program is wrong, not right: `f` has no `owns(g.data)`, and the log has `permission` @ 20 beside the exit 3 (S/il-analyst-F4b/out/z12_global_move_no_loop.c.base.c23.log). Nor is it `struct buf s = g;`: that half alone (z12a) is a plain `permission`, exit 1. m8.md: "ends as exit 3 beside the right `permission` error (the function has no `owns(g.data)`)". Status: "moving a structure with an owning member into a `static` one and back, beside its right `permission` error".
4. **Missing in status-draft.md:5-6:** E9's program still ends in a time-out (exit 3). The page also names a third kind, calls that lend beside a literal; say "among others".
5. **Overstated.** status-draft.md:22 "whole-corpus proofs ... green each time" and process.md:634 "the refusal texts ... green each time". p2, p3 and F4's second build had no refusal run (log 12:03; il-analyst-F4b-report-1, "Not run"). Write "the regeneration of the corpus and the self-test were green each time, the refusal texts wherever they ran".
6. **status-draft.md:13** "New tests through the harness": 124 runs are 27 new and 11 existing files; 186 runs are 51 files. Write "New and changed tests".
7. **status-draft.md:8** the lint is not in `f3/`: "in `internal/pending/s21/f3/` and `lint/`". Line 8 "with a false error": audit 6 also found exit 3 on right programs (B7, B8).
8. **Deviations to add** (status-draft.md:20): more whole-tree proofs than §7's two a commit, of builds that did not land (p4, p5, f4); F3's harness run stopped, no result; `lint_bound_exemptions` and one loosening of 2L not audited; the handoff edits of item 9.
9. **Handoff outside the row's passage** (plan §2: only its lines in §1 and §3, and §8). The draft also edits line 175 (S19 changed the same line: a sure conflict), §6 and §7. Restore those three; put "the exit 3 at a loop is mended by `6ae35522f3`" into s21.md, "For the join". §2 step 6 and §8 are edited by every row: fine.
10. **Record 0087, status lines:** "the texts of items 1 to 3 below are the ones from before the code": make it "1 to 4". Question 2307's limit is only in part3/record-0087-with-2307.md.

## Q2. 2310: stated in full but for its class; (a) as worded is not what I would recommend
**Soundness:** fails closed, and it says so first. The options and their consequences are there.
1. **Blocking: the named shape is too narrow, 2308's mistake again.** README step 2 keeps today's value only where `<site> = NULL;` follows the store. So this right program is lost too, and its member is NOT null when an iteration ends:
   `while (i < 3) { if (s.data != NULL) r = *s.data; if (i == 2) { free(s.data); s.data = malloc(sizeof(int)); s.n = i; break; } i = i + 1; }`, with `s` filled before the loop (or null, if `malloc` failed).
   The base starts the flag true (`s.n = i` stores an `int`) and every iteration that ends keeps the value; the next version starts it false. The same holds for `return`, `goto`, and a store in code that never runs. `s.data == NULL` in the invariant does not help here. By reading of lower.cpp 5580, 5644 and f4b's rule; not run. An audit would find it, and (a) would then end at M8 by its own rule.
2. **A better (a), by reading, not built:** turn the rule round once more. Start false **only where the loop surely ends an iteration with an unfilled block in the member**: the store stands in the loop's own statement list, under no condition; the block is surely an unfilled new one; nothing after it touches the member or can fill it; no `break`, `goto`, `return` or `continue` follows; the conditions of the second build hold as well. There today's back-edge row fails whenever that point is reached, so what verifies today is lost only where no iteration gets past that store: code that never runs, the limit he accepted in 2308. The pin has this form. A store under an `if` keeps today's false alarm. This also answers the auditor's "no rule by syntax passes": his counterexample, a null store under a condition, keeps today's value.
3. **Proposed text for the options** (handoff.md:190-191, questions.md:5038):
   "(a) One more version in session 2, with one audit: the tool changes its answer only for a loop that stores a new, unwritten block into the member in every iteration and leaves it there. The pinned program then verifies; a loop that stores it under an `if` keeps today's false alarm. By reading, not yet built, what can be lost is a loop in which no iteration gets past that store, as in 2308; a pin and a sentence on the Memory page say so. If the audit finds another loss, F4 goes to M8. (b) M8 now; the false alarm stays and the row closes with one flip less. (c) No loss at all: the same as (b)."
   Drop "so some shape is always lost" and the sentence about `s.data == NULL`. I would recommend this (a), with (b) when there is no answer.
4. **"About three hours, by what the last version took"** is not what the log shows: repair 61 min (17:39 to 18:40), audit 17, a proof 29 (18:04 to 18:33), the lint suites 20. Write "about two hours of the session, by the log".
5. f4/README.md: "a rule by syntax can always be refuted by one more shape" and steps 1 and 2 change with this; add the program of item 1 as a test.

## Q3. Not yet: F3 nearly, F5 no
1. **Blocking: `f3/list.txt` does not exist;** f3/README.md:21 runs `$(cat f3/list.txt)`. S/close/f3-list-all.txt has 98 names, 12 of them the first F4's tests, which `f3-src-tests.patch` does not hold. Save the other 86.
2. **Blocking: `part3-src.patch` has no base left.** It is cut on p2 (`9abb4e5424`), whose ref the close deletes; it applies neither on HEAD nor on p6 (`git apply --check` on both). Save `git diff 1a51161637 9abb4e5424 -- src` (61 KB) as `part3/p2-src.patch`, with a README: base, order, the unfinished runs and the finding of il-analyst-O2-report-2.md.
3. **Blocking: programs that exist only under S.** F5's (S/il-analyst-O/progs/f5*.c, S/il-analyst-O2/p3/*.c); E9's, which 2302 and record item 6 send to M8 "with the edit that was measured" (S/t0/g_e9_*.c, S/il-analyst-G/e9edit.py); Audit I's, which m8.md cites by name (S/auditor-I/p: e55, h57, h61, h20k, h20n, t02, t03). Under 1 MB in all; name the paths in m8.md.
4. **Should fix, the tools.** With `S` re-pointed to s2, `cmprefusals.py base N` and the proof commands look for the base in s2, but it stays in s1. Add to s21.md:6: link `base`, `b1` and `frozen/{base,b1}` from s1 into s2, or pass s1's paths; never move them (their include/ is compiled in).
5. **Should fix, s21.md:10** "82 to 141 s a program": on the loaded lane the positives took 205 to 296 s against the 300 s limit (il-analyst-O2-report-2.md:32-33). Say both.
6. **Should fix, order of F3 and F4.** Both patches create `selftest_cases123.inc` and edit lower.cpp; once F3 is in, f4-src-tests.patch no longer applies as it stands. Say so in s21.md:9.
7. **Should fix, for the join:** m4.8.md:364 (E4) and :653 (E21) still read as open.
8. f3/README.md:13 "the three pins": the patch turns two of them into verified tests. Name the pins meant.
**Checked good:** both `*-src-tests.patch` files apply on HEAD; `2L.patch` goes on with `--3way`, conflicts in the three files the README names, and its pre-images are blobs of `6c2ac6d9fa`, so it survives the refs. b1's src equals HEAD's.

## Q4. No page sentence depends on F3 or F4
- memory.adoc:4303-4312 (chains, the middle owner, the structure copy, F5's invariant) describes the committed tool; the copy sentence stands. The four pins are in the tree. encoding.md has item 5 only; 0054 to 0056 are not amended yet.
- **Should fix, record 0087:** "Pinned as right programs that stay refused: ... a read after `s = make();`". That pin (`owning_field_loop_given_read_false_alarm.c`) is only in F4's patch. Add "(with F4, not committed)", and check the middle-owner pin in the same line.
- Note: item 1's "it now has live places (item 2)" is covered by the "not built yet" beside it.

## Checked
In the sources: the diff against HEAD, the untracked notes and READMEs, the status draft, the log, audits 8 to 10, plan §2, §5, §7, the suites' logs, `git apply --check` of every patch, the handoffs of s19, s20 and m4.8. No `expect:` line under tests/ or doc/ changed from 1a51161637 to HEAD (the lint fixture's two are 2304's).
From the brief or the log, unverified: the owner's typed answers, the proof counts of Commits 1 and 1b, the harness counts.

## Needs
Before session 2 builds F4: the program of Q2 item 1 on the base (and on frozen/f4b, if it is kept). The cleanup paragraph, machine by machine, once done.
