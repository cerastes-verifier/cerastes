# S15 session 4: its passages for `internal/handoff.md` (2026-12-28)

Written for the session that writes the joint handoff (the C++ library row's). What the joint check says is that session's to fill in. **Question 1540 is open: no passage says that the owner has answered it.**

## For "What a user gets"

- **A function like `strchr` can say that its result is a string** (S15, Part S; the annotations page, "A result inside a string"): `CERASTES_ENSURES(r, cerastes_string(s) && (r == NULL || (s <= r && r <= s + cerastes_strlen(s) && cerastes_string(r))))`; the caller declares `char *p = find(line, ':');` and, under `if (p != NULL)`, passes `p` on to a function that takes a string. In a loop: an index, and the pointer declared in the loop body (the page has the example).

## For "What a user may have to change"

- Nothing. No program that verified before is refused or changes its verdict.

## For section 1, "State"

- **S15:** session 4 is closed (branch and worktree `s15`). In the joined tree: `1e0bce93cc` (record 0078 items 11 and 12), `f41651cd1b` and `c163df4f3b` (the lint after Audit AL2, and Audit J's test), `789d35db1d` and `8416b24f2b` (Part S, a string atom on a result). Audits S, L1 (Opus): no wrong program verifies, nothing blocking.
- **Part P is complete and NOT landed** (the address of a `const` object as a pointer's initial value: `static const int *gp = K;`): one commit on the branch `s15-part-p` (its `internal/pending/s15/s4/part-p/README.md` says how to land it). **Nobody merges that branch before question 1540 is answered.** Its Fable audit found a wrong verification in it, in C++, which is closed and read again; it was never in a commit of `s15` or `main`.

## For section 2, "Owner steps"

- **Answer question 1540** (section 8). With (a), any session can land Part P by the README on the branch (merge, the three expectations, the proofs on the new base), and then a full check, joined with another session's.
- **Review when you like** (`internal/questions.md`, "S15 session 4"): 1541 (a pointer inside a table or a structure to a `const` object stays refused, M8: the 15-minute rule took the recommended answer), and on the branch 1542 to 1544.
- **Question numbers:** S15 used up to 1544; its session 5 has 1545 to 1599.
- **Branches to keep:** `s15`, `s15-part-p`.

## For section 3, "The next session's first steps" (replaces the paragraph on S15's session 4)

**S15 `const` objects, session 5** (branch and worktree `s15`; the plan's §4, "Session 5": Part M, Commit 8, `const` members; Part D, Commit 9, the tutorial's section, record 0078 "As built" and the row's close; record 0078 item 10). 4 sessions used of the planned 5, likely 6. **Read `internal/notes/s15.md` first,** "What session 4 found".
- **When:** after the joined tree of 2026-12-28 is in `main`. **Before it, or as its first step: Part P,** if question 1540 is answered (a): the README on `s15-part-p`.
- **First steps:** merge `main`; a session directory `build/s15/s5` with session 3's tools (`internal/pending/s15/s3/tools/`) and session 4's (`internal/pending/s15/s4/tools/README`) re-pointed; the build, a new baseline; table T-M before the amendment of item 10, which the advisor (Fable) reads before it is filed; T-F of Part M's pins (all "survey": one question to the owner, **with measured outcomes**).
- **Two inputs of session 4:** a `const` member that holds a pointer is a new way for another file to reach a mutable global before `main` (C++; `edges.py` and `fuzz.py` of session 4's tools look for that: they write pointers to `const` objects, so they need Part P in the tree, and a frozen build and directories of the new session in their first lines); and the lint's notes in `m4.8.md`, "From S15 session 4".
- **Fable** (1401): the advisor's read and Audit M (120 min).
- Command: `cd /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15 && claude --agent orchestrator --model opus --effort xhigh`, first message `S15 session 5`.

## For section 5, "Known gaps carried"

- **What S15's session 4 leaves** (fail closed; record 0078 item 12 and "As built"; `m8.md` and `m4.8.md`, "From S15 session 4"; on the page). *Refused:* a pointer that is assigned such a result (`p = find(p + 1, c)`), the result as an argument without a variable, a call through a function pointer, `cerastes_strlen(p)` of the caller's variable in a `check`. *A false alarm:* a zero stored at the result or behind it, into the caller's own string parameter, before the next string call. *Slow:* such a call over a local array or an allocated buffer, about a minute; several belong in several files. *Words that mislead:* without the null test the message says that the pointer "points outside the string". The `const` object's address in a member or a table's element (1541: M8).

- **Owed to the next session that may touch `scripts/check.sh`:** its two floors for the self-test still say 5938 and 1895; with Part S the counts are 5,947 and 1,906, so a loss of its cases would not be noticed. (The tree under the joint check was not to be changed.)
- **The worktree `s15`'s `build/` is of Part P's source:** rebuild it.

## For section 6, "Process notes"

From S15 session 4: [a read-only object is no wall for a rule about what another file can reach: ask of every new carrier of an address who else can start there]; [measure a pin's new outcome before you ask the owner about it]; [a shard runner that returns 0 on a failed test hides it: read the summary lines, and fix the exit status]; [two parts in one tree: each agent keeps one patch per part, and the first part lands while the second is repaired]; [never write that the owner has answered before he has: the draft of a passage says OPEN].

## For section 8, "Questions for the owner" (open)

**1540. Part P: may two existing tests change their expected outcome, and one self-test case get another program?** It fails closed, and it waits for your word because existing `expect:` lines change only with it. Part P is your 1504: a pointer with static storage may start at the address of a `const` object (`static const int *gp = K;`). It is finished and audited on the branch `s15-part-p` and changes no other verdict, tag or line of an existing test (two more refusals get other words). Three places pin the refusal that it lifts; measured on the built code, in C23 and C++20:

| Existing expectation | The program | Today | With Part P |
|---|---|---|---|
| `tests/memory/negative/const_array_reject_ptr_global_init.c` | `static const int K[3] = {1, 2, 3};`, `static const int *gp = K;`, a function that returns `gp == 0 ? K[0] : 1` | refused at line 9 | `error permission @ L13`: the function reads the global `gp` and its contract does not say `cerastes_reads(gp)`, as for every global |
| `tests/memory/negative/const_stat_scalar_reject_ptr_global_init.c` | `static const int K = 5;`, `static const int *gp = &K;`, `main` returns `gp == NULL` | refused at line 11 | `verified` |
| the self-test case `rosg1rej_k12_ptr_global_target` | a mutable pointer global that starts at `&K` | refused | accepted |

- **(a) (recommended):** the first test stays where it is with the new line; the second becomes an ordinary test, `const_ptr_init_scalar.c`, whose `main` gets one line more, `CERASTES_CHECK(*gp == 5)`, with a twin that checks `*gp == 6` and fails; the self-test case gets a `static` local pointer, which stays refused with the same message. Part P lands.
- **(b):** all three stay, Part P is not landed, its branch is deleted, and the messages go on saying that such an initializer is not supported.
Default: none; without your word nothing changes and the branch stays.
