#!/usr/bin/env python3
# usage: handoff.py <M4.7's handoff> <out>: M4.7's handoff with M5b session 2's state (this session's text only here)
import sys
t = open(sys.argv[1]).read()
def sec(a, b):
    i = t.index(a); j = t.index(b) if b else len(t); return t[i:j]
s4 = sec('## 4. Rules for every session', '## 5. Known gaps carried')
s5 = sec('## 5. Known gaps carried', '## 6. Process notes')
s6 = sec('## 6. Process notes', '## 7. Acceptance')
h47 = sec('**What M4.7 gives a user:**', '## 1. State')
i = s5.index('- **Unsound on every version, being fixed: question 1020**'); j = s5.index('- **Unsound where another file breaks the trust')
s5 = s5[:i] + '''- **Unsound for a program built with clang, found by M5b session 2, no test:** `sizeof(int __attribute__((mode(__QI__))))` is 1 for EDG and gcc and 4 for clang. EDG keeps nothing of an attribute on a type-id, nor in about thirty other places (`[[omp::directive(...)]];`, before `static_assert`, on `(void)`, of a `using`), so cerastes accepts
  each unseen. The fork reports them now; the pin move refuses them (`internal/notes/m5b.md`, "Owed by the pin move" 15).
- **Closed by `q1020-main`, unsound on every tree without it:** 1020 (a macro that sees an annotation) and 1021 (`#if` arithmetic at the width of `int`). What 1020's comparison leans on and does not close: record 0011 item 4, its last bullet; two of its failure paths (a signal, the time limit) have no test (M4.8).
''' + s5[j:]
s6 = s6.replace('`internal/notes/process.md`. ', '`internal/notes/process.md`. From M5b session 2: [before a rule that lists bad forms is built, try whether the two things can simply be compared: 1020]; [`format.sh --check` does not see a file git does not track: `git add -N` first]; [never move a tree under a running self-test]; [a macro an interface shows to a header is one the program can test]. ', 1)
head = '''# Handoff after M5b session 2 (2026-12-23), on top of M4.7 session 5: two more unsound forms closed (1020, 1021); the EDG fork has Parts P, A and I; all of it in `main` and pushed on your word; next: the planning of M4.7's sessions 6 and 7

**Who reads this:** every session, all of it, after `CLAUDE.md`. It is kept short on purpose (owner, 2026-12-04: at most 250 lines; it holds the state, the next session's first steps, the owner's steps and the open owner
questions). Everything else is in `internal/notes/` (`internal/notes/README.md` lists the files), `internal/questions.md` (every settled question) and in git. A session adds nothing here but its own state, steps and open questions.

**`main` holds M4.7 session 5 and M5b session 2 since @@PUSHED@@** (one fast-forward to `m5b`, pushed on your word: "You can handle each of these steps in concert with the other agents"). **S12** runs on its own branch (a `return` inside a loop); its handoff wins for its row.

**M5b session 2 found two ways in which `main` reports a wrong program as verified, in every version, and closed both on your word** (`internal/questions.md`, "M5b session 2"):
- **1020:** a macro of the program can see that an annotation is nothing to another compiler (`#define OPT(...) __VA_OPT__(+ 1)`, `return 1 OPT(CERASTES_CHECK(1));` was verified as 2, the binary returns 1). `cerastes verify` now preprocesses a program twice more, with the annotations and as another compiler reads it, and refuses it where
  the two differ outside the annotations (`annotation_changes_program`; record 0011 item 4).
- **1021:** EDG computes character constants, and in C++ comparisons and `true`, in 32 bits in an `#if`, compilers in 64: `#if ('a' << 25) < 0` took another branch. The EDG pin gets three small fork commits, one a diagnostic that `verify` makes an error.

'''
state = '''## 1. State

- **Git.** `m5b` = `main` (`a2c6abbe`) + `q1020-main` (`958fdcbb`: both fixes) + `m4.7` (`225bb99e`) + `876c57f6` + this session's documents. **`958fdcbb` alone had no full check;** the merged tree had. `main` = `m5b`, pushed.
- **The full check** of what `main` holds is S12's joint one (`2107d8544d` = S12 + M4.7 session 5 + the fixes of 1020 and 1021; clang4, 64 jobs, the long tier in): @@CHECK@@ (M5b's own check was stopped on your word: 21,239 test runs passed, 0 failed.)
- **M4.7's own full check** (`e29ce979`, clang4): red on one time limit under load that passes alone, every other result green (its status entry).
- **CI:** nothing of M4.7, 1020 or 1021 has run there. Look at macOS first: if a header of its SDK defines `_Static_assert`, every program that includes it is refused (fail closed; `annotation_checks.cpp`, `fixed[]`).
- **Pins:** EDG **`c8a18a5c47`** (the fork branch `cerastes-1021-fntype`; without M4.7 it is `602e10f496`, `cerastes-1021`), Silicon `6b540aa45e`, vlibc `3e4d20f`.
- **The EDG fork:** the local `cerastes` = `707518db46`, pushed on 2026-12-23. It holds both pins, Parts P, A and I and the four fixes of session 1's audits. EDG's suites there: upstream's own differences and nothing else. **No session pins this tip before M5b's pin move** (`internal/notes/m5b.md`, "Owed by the pin move"
  1, 14 and 15: unsound without them). The clone is `/home/matt/Documents/cerastes/edg-compiler` (`~/Documents/compiler` links to it; its own checkout is yours); remotes `cerastes-verifier`, `origin` (the fork), `edgcpp` (upstream, push address disabled).
- **Machines.** M5b keeps, here, the worktrees `.claude/worktrees/m5b` and `m5b-fork` (branch `cerastes-m5b` = the fork's `cerastes`) and 2 MB of `build/m5b/s2`; on the box `~/cerastes-m5b/` as session 1 left it (20 GB: `base` at `e2ef3ab2`, `compiler`, `edg-suites` with runs U, T, T2, J: session 3's suites start from it; nothing of session 2 ran there). M4.7 keeps the box's `~/cerastes-m4.7/base` for its sessions 6 and 7.
- **What this session left:** `internal/notes/m5b.md` (what the pin move changes and owes, what the fork's events carry), `internal/pending/m5b/` (`record-drafts.md` 1 to 9, `upstream-sections.md`, `s2/`), `internal/edg_bugs/0025` to `0031`, `internal/questions.md` "M5b session 2".

## 2. Owner steps

1. (Done on your word, 2026-12-23: the fork and `main` are pushed.)
2. **Look at the CI run of that push** (@@PUSHED@@), macOS above all (§1).
3. **S12 merges `main`** (documents only, if it took `876c57f6` as agreed) and comes next into `main`, after its own full check.
4. **Then a planning session for M4.7's sessions 6 and 7** (your message of 2026-12-23), from `internal/notes/m4.7.md`, "For sessions 6 and 7". **M5b's session 3 can run beside them** (§3). **M5b's pin move** gets its planning after them (your answer 1001: right after M4.7), from `internal/notes/m5b.md`; its list of `expect:` lines for your word is there.
5. **Review** `internal/questions.md`, "M5b session 2", 1022 to 1026 (settled without you): 1022 first.
6. **File** the EDG bugs upstream when you like: `internal/edg_bugs/0025` to `0031` are new, `0023` and `0024` were run again; none blocks cerastes.
7. **The old computer** (`mborland@192.168.1.167`): stopped at 19:51Z under M5b's 16 jobs, up again at 20:40Z with your overclocking off. S12 found it unstable again (two more restarts, the last at 17:02 New York time): §4 says "not for long runs". M5b removed its lane and image there.
8. **Delete when you like,** once `main` holds this branch: the branches `q747-main`, `q1020-main`, `q1020-m47`, `s16` (keep `m4.7` and its worktree); on GitHub `s16-c`, `s16-next`, `s16`.
9. **Carried:** the review of the questions listed in `git show a2c6abbe:internal/handoff.md`, §2 step 6; macOS CI after the push (its step 5); the parallel lint as a side session (its step 11). **Question numbers:** M4.7 used up to 803; M5b has 1028 to 1049 left, S12 1100 to 1149.

## 3. The next session's first steps

`plan.md`'s order: **M4.7's sessions 6 and 7** (their planning first: the self-tests of `check.sh` in parallel as the first item, then question 738, unsound, before the rest; best after S12 is merged), M5b's pin move, S10 Security evaluation, S12 (running), S13, S14, S15 at any time before M4.8, M4.8. Whichever session reads this first:
- **CI** after the push, macOS above all (§1).
- **S12 and M4.7's row are joined on `s12`** (`2107d8544d`, 2026-12-23): M4.7's sessions 6 and 7 start from the `main` that holds it.
- **A full check on a loaded machine** can lose a test to `cerastes verify`'s own 300 s for Silicon (a `.vpr` self-test case has 1800 s since `accbd32e`): run such a test alone before you look further. Three `merge_sort` tests of the long tier take about 7 GB each: 10 jobs in 46 GB hold here.
- **A user meets two limits of M4.7's row at once** (fail closed; `internal/notes/m8.md`, "From M4.7 session 5"): `push(&head, -1)` and no list built by `push(&head, i)` in a loop (sessions 6 and 7, question 803).

**M5b session 3** (`.claude/plans/m5b-edg-fork.md`, §0 and §4: Parts O and C, the close of the fork half). You start it with `cd /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b && claude --agent orchestrator --model opus --effort xhigh`, first message `M5b, session 3 (.claude/plans/m5b-edg-fork.md)`. Its likely fourth session may not be needed: P, A and I took one.
- **Read** the plan, this file (§4 binds), `internal/notes/m5b.md`, record 0074 item 14 from "Hiding by lookup" and item 16, `internal/pending/m4.5f3/s2/reports/edg-fork-report-4.md` §5.
- **Step 0:** is the fork pushed; upstream's tip (question 1009: merged only if no conflict under `src/`; it stood at `6c9d69db9f`, notes only, on 2026-12-23); lanes `m5b-fork-o`, `-c` from `cerastes`; the tools in `internal/pending/m5b/s2/tools/` (their paths name session 2's directory; `sft2.py` calls `cpfe` itself, so a test of a new option also needs `util/eccp.sh`, and a C and a C++ test must not share a name).
- **Added by session 2:** the five suites once more at the tip (last run at `645ed75862`); the final rehearsal on the tree the pin will move from (this one plus M4.7's sessions 6 and 7), with the reader's two rules (`internal/notes/m5b.md`, "Owed by the pin move" 14 and 15); the front end's own `noreturn` events (stop them in the fork, or allow them in cerastes).
- **Fable:** you asked to spare it (88% of the week on 2026-12-23). Audits O and C can be one round, as P and A were.

'''
acc = '''## 7. Acceptance

M5b session 2's, by its plan's §9: met, but the full check's line in §1 and what the status entry lists as not run. Session 3's: its plan's §9. M4.7's sessions 6 and 7 get theirs with their plan.

## 8. Questions for the owner

None is open. Your answers of 2026-12-23 are in `internal/questions.md`: 1020, 1021 and 1027 in "M5b session 2"; 738, 740, 789, 800, 801 and 803 in "M4.7 session 5" (all but 789 are built in M4.7's sessions 6 and 7, whose planning brings you the list of `expect:` lines that would change).
'''
open(sys.argv[2], 'w').write(head + h47 + state + s4 + s5 + s6 + acc)
