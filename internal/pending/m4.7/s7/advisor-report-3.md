# Advisor report 3 (M4.7 session 7): the checkpoint before the close

**Verdict: proceed after the changes.** Three findings block the close commit (F1 to F3), and so does the full check until it is green at `c7b33450`. Of your questions I settle four (1, 3, 4, 5). Question 2 is not determined: it waits for one probe, and is the owner's if a binary contradicts it.

W = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7`. I ran no build, test or verifier. The brief names no report path, so this message is the only copy.

## Blocking
**F1. `main` has moved, and the drafts say it has not.**
- `main` is `0becf236`, nine commits past `6064d2ed` (09:15 to 11:39 New York, documents only). They hold the plannings of S13 and S17, the triage of M4.8, and the owner's decision to defer S10 to the end of M4.
- False today:
  - handoff §2 step 1: "`main` has not moved since `6064d2ed`: a fast-forward". `merge --ff-only` would fail.
  - handoff §1: "`m4.7` = `main` (`6064d2ed`) + ...".
  - handoff §3: the order "M5b's pin move, S10 Security evaluation, S13 ...", which contradicts the owner's word of today.
- **Fix:** merge `main` into `m4.7` before the close commit. It is documents only, so the check at `c7b33450` stands. I count one conflict each in `internal/handoff.md`, `plan.md`, `internal/questions.md` and `internal/notes/m8.md`.
- **Keep from `main`'s handoff:** the S13 and S17 parts of §3, the Fable read of S13's diff owed before M4.8, and S10 after M4.8.
- **New step 1:** "`m4.7` holds `main` as of `0becf236`: a fast-forward, unless S13 or S17 landed first". Look at `main` again right before the commit.

**F2. A suspected hole is named nowhere, and handoff §5 reads as if there were none.**
- Audit P, item 4: a program may define `memmove`, `bcmp` or `stpcpy` with its own contract (`memcpy`, `memset`, `memcmp`, `strlen` are refused). He had no contradicting binary. His probes (`audit-prag/n/rn_*.c`) only define and call the function, so they could not show one.
- Inferred by me: gcc and clang write calls of `memmove` for a shifting loop, and clang writes `bcmp` for `memcmp(..) != 0`. This is the `__divti3` family. Record 0076 item 8, the page, `m8.md` and §5 do not name it.
- **Do now:** the probe under "Needs".
  - *A binary contradicts it:* the question is the owner's. Recommended default, fail closed: refuse these names like vlibc's, before the close, with an audit read and the check again. Leaving it for session 8 accepts a known hole, which only he can do.
  - *None does:* name it as suspected in §5 and `m8.md`, for session 8.
- **§5, replace** "the forms known to give, take or replace a name, a register or a layout unseen are refused" **by** "the forms shown to do so are refused; a program's own `memmove`, `bcmp` or `stpcpy` is accepted, and a compiler may call it by itself (Audit P, item 4: <the probe's result>)".

**F3. The proof was not of the final code.** The `all` run ended at 18:07Z. The last form of 836 was written at 18:12Z (state log; the file times agree).
- **Status, "The proofs", replace the first sentence by:** "The session as one stack against its base (`6064d2ed`), with 836 as it was before its last widening: every existing program's Viper and map unchanged (31,064 files), no refusal's text changed, five existing files with another outcome, each approved. The widening only adds refusals; its evidence is its own 24 runs, a search of the C++ files, and the full check."

## Question 1: false or too strong
Settled; no soundness content. Should fix:
1. **Status, "Older holes, found by one question of the advisor and the audits that followed it".** The advisor found `weak`. The edg-backend found `redefine_extname` and `pack`. The planned Audit S2 found 834 and 835, Audit P the four of 836. Write: "found by a question of the advisor, by the agent that closed the first, and by Audits S2 and P". Correct the same claim in:
   - the handoff's "What session 7 gives";
   - `m8.md` ("an advisor's question and three audits");
   - `process.md` ("the audits that followed the thread found seven more").
2. **Status, "five re-reads and Audit P":** four re-reads (B1R, S2R, F, R1).
3. **Status, the corrected predictions.** Plan §8 and handoff §4 want them listed in the entry, not by a pointer. From the reports I count eleven:
   - `pred_addr_loop_{refold_kept_cell, reject_do_while}`;
   - `pred_place_loop_{fill_count_after, fill_dropped, two_places_other_count, pop_kept_cell, pop_no_store, pop_store_unowned, reject_do_while, reject_assigns_n}`;
   - `static_local_ext_leaves_assign_value`.
4. **Handoff §1, "CI: nothing of this branch has run there".** `origin/main` is `6064d2ed`, which holds session 6, and that commit answers a macOS failure of CI. Write: "nothing of this session has run there; `6064d2ed` corrects the macOS failure of the run before it".
5. **Handoff, "What a user may now have to change"** leaves out the likeliest case. Add: "a `static` local whose address goes to a function of another file, where the file also calls one that returns a permission or heap memory: declare it at file scope; and library constants, `assert` or `errno` in the body of a `pure` function".
6. **`process.md`, "Three re-reads in a row each found one spelling":** the advisor found the constants, Re-read S2R the library member, Re-read F the typedef. Write "An advisor's read and two re-reads".
7. **`process.md`, "Two hand-made cases were first to be marked as library functions":** not what happened. Seven cases got the library mark and kept it, as the encoder's view has it. `owning_cover_pick_leak` was first to get a body for `get`, and got two marks on `pick` instead.
8. **`internal/questions.md`:**
   - The header says "828 and 829 the owner's": it is 828 to 831, with 832 to 836 settled.
   - 831 (2) still says that `get` gets a body.
   - 836 still says "with C linkage". The built rule also takes every C function and file-scope variable, `static` ones included, and in C++ non-member functions with internal linkage and global variables.

The commit hashes, the test counts I compared with the reports, the flips and the count of nine holes hold.

## Question 2: unsound and not named
Not determined until F2's probe. Beside F2:
1. **A `check` in a `pure` body that nothing reads is accepted and never proved** (Re-read S2R, `u1_check_in_unread_body`: `verified`; the edg-backend repeated it). The pages say that such a body "is not checked", but not that a `CERASTES_CHECK` in it passes silently. The drafts do not mention it.
   - Add to §5: "A `check` in the body of a `pure` function that nothing applies is not proved, and the file is reported verified (the page says that the body is not checked)".
   - Add to `m8.md`, at "The lasting form of 834's scan": "it closes this too".
2. **Pages, for Part D's list:**
   - that sentence about the `check`;
   - the trust in one definition of a C++ `inline` function, which the record and §5 have and I found on none of the three pages;
   - `verifying.adoc` near line 1319, which says that a condition naming a library variable is left to the compiler, while in a `pure` body it is now refused.
3. **Notes:**
   - Any `#pragma STDC` is accepted, `FENV_ROUND` included, which clang may act on: reopen with floating point. The inventory row names two forms only.
   - No test has a dispatcher with a result block (test-mutator-b, report 2): `m4.8.md`.

P3 and its callback form, the write without a right, the `static const` array and code under `#ifndef __CERASTES__` are stated already.

## Question 3: whose were 832 to 836
**Settled: yours to settle.** Each fails closed and changes no existing `expect:` line, Viper file or golden, so the standing rule does not reserve it. 823 and 827 are the precedent. I read the plan's stop rule as meant for a hole left open. Two things must be said:
- **833 and 836 went to no advisor first**, as the rule asks. I ratify both now. Write in the status: "832, 834 and 835 with the advisor; 833 and 836 by the orchestrator, ratified by the advisor at the close".
- **The advisor asked twice that the owner be told "with the next message"**; the state log shows no such message. Add to the deviations: "you were not told of 832 to 836 during the session".

**"You can reverse them" is not fair as written:** a plain reversal reopens a hole. Write in the status and in §2 step 4: "833 and 835 can refuse ordinary code, and so can 836 (a function named `__x`). Each closes a wrong verification, so the choice is a narrower rule: for 833 the literal forms that all three read alike (M8, needs a source scan); for 835 `extern inline` (sound, M8), or treating such a function as one without a body (changes accepted Viper)".

**Alternative:** holding them for his answer gains nothing in soundness.

## Question 4: the two things you alone read
**Settled: enough, no further read before the close.** I read both in the landed commits.
- **836's widening:** `symbol_is_name` only adds refusals. Class members and vlibc's names are rightly left out.
- **The lint's guarded row (B1):** `unit_occurrences` visits every node kind the parser builds. A row must have exactly the condition of one evaluation, and every evaluation must be covered. A text it cannot read is refused. Two mutant classes guard it. It changes no emitted Viper.

Write "read by me, and by the advisor at the close (reading only)", and add both to session 8's Fable read.

## Question 5: is 837 put fairly
**Settled: fair on soundness; three facts are missing.** I agree with recommending (a).
1. **It needs his word on `expect:` lines.**
   - (a) changes `pred_addr_loop_reject_measure.c` (L72) and `pred_place_loop_reject_measure.c` (L71).
   - (b) also changes `pred_addr_loop_reject_two_locals.c` and `pred_place_loop_reject_two_places_one_loop.c`, and perhaps `pred_place_loop_reject_place_and_local.c`.
   - Add: "Your yes covers these files. That is why no default is built without your answer: (c) stands".
2. **No spike ran it.** After "The advisor found no reason of soundness against it" add "by reading only; no spike has run it, so a spike comes first, and if it fails the form stays refused".
3. **"About two hours" and "about four hours" have no source** that I found. Call them your estimate or drop them. Keep "may need a second sitting", and say it for (a) too: session 8 already has Part Q, the diagnosis, Part D and the Fable read.

## Checked
- **Read:** the drafts, the state log, all eight audit reports, the edg-backend d, f and g, il-analyst-e, test-mutator b and c and lint-owner reports, both advisor reports, plan §1, §7 and §8, record 0076 items 8 and 19, the changed page text, the code of `c7b33450`, the lint diff of `5b447159`, and the tips of `main`, `origin/main`, `s13` and `s17`.
- **Taken unverified:** every run and native result, the machines, and the full check (PENDING).

## Needs
1. **The full check's result** at `c7b33450`.
2. **F2's probe, native first:** `int memmove(int x) { (void)x; return 0; }` beside `void shift(int *a, int n) { for (int i = 0; i < n; ++i) { a[i] = a[i + 1]; } }`, with a `main` that returns 1 when `a[0]` did not change. Build with gcc and clang at `-O2` and `-O3`, also with `-fno-inline`. The same for `int bcmp(int)` beside `memcmp(p, q, n) != 0`. If a binary is wrong, write the annotated program and run `cerastes verify` on it. Send me the outcome: it decides F2.

