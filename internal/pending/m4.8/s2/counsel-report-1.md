**Commit F: proceed (one gap to name in the commit message). Commit M: proceed after items M1 to M3. 8 questions answered, none sent back.** No finding is unsound: tests and scripts only, no existing `expect:` line or golden changed, no `src/`.

## Commit F (F18)
No blocking item.

**F-Q1. Do the pins say truly what they pin? Yes** (no soundness content; read by hand against C).
- `..._inv_read_false_alarm.c` is right in C: `p->v[0]` is written before the loop, nothing unwritten is read, the block is freed once. `permission` at L23 is a false alarm, fail closed.
- `..._inv_read_wrong.c`: `q[0] == 2` is false at entry; `v[0]` is never written before L47; the block is freed before L69. Each row matches its cause.
- `..._array_wrong.c`: `pk[i + 1]` is `a[3]` at i = 2; `*pk` is 1, not 2. `..._param_wrong.c`: `pk[3]` is outside `reads_range(p, 3)`; the loop ends with `pk == q`, so `r == *p` is false in general.
- `struct_owning_..._wrong.c`: `t.n` is 2 at L28. The two reject files match the probes' refusals.
- The corrected rows are all in new files (question 160's precedent), and each file says so.

**F-Q2. Is a shape left out? Yes, half of shape (i)** (fails closed; should fix, not blocking).
- F18 (i) is "an element of an allocated structure **or of a moved written atom**": `internal/notes/m4.8.md:42`, `m4.8-triage.md:99`, record 0064 lines 1424-1427 ("Listed false alarms"). S20's eleven programs hold only the first half and V's report does not mention the second. I found no pin: `loop_written_atom_walk.c` and `written_struct_walk.c` read a scalar or member, `loop_written_moved_owns_false_alarm.c` is question 79's liveness amount.
- Do: one program in both modes, then its pin or pair, in this session. Two locals of `struct s { int a; int v[2]; }`, `q` moved between them in the body, invariant `(q == &x || q == &y) && cerastes_owns(*q) && q->v[0] == 2`. Record 0064 predicts a false `permission`. Until then the commit message says "F18 but for the moved written atom of (i)".
- The rest is covered. (ii) by `reject_pure_struct_pointer_parameter.c` L13: same tag, at the function's line. (iv-a) is held for the join; its line numbers are right.

**F-Q3. Are nine reasons by reading enough? For this commit, yes** (record 0067 item 10: "a twin or a stated reason"). **But "they go into the corpus reading" does not work by itself:**
- These shapes are new, so absent from the base's regeneration, and the corpus run mutates only that. It can neither show nor kill them. Enter the nine by hand in `survivors.md`, or give them to the last session's step 4 ("the rows' new tests"); one line in `internal/notes/m4.8-s2.md`.
- 2212 accepts four named classes at the close. Fitting: the four false_alarm groups (shadowed), V162 (C cannot reach it), V361 clause-dropped (redundant, if the type's range row is named). **Not fitting: V164 and V361 bound-widened, and array_wrong V97** ("the program's own bound", "the twin's own check"). They need a twin or a named class by the close.

## Commit M (mutate.py)
**M1 (question 3), should fix before the commit. Can `undecided` hide a tool failure? Yes, one kind; a survivor, no.**
- `timed_out` also accepts the harness's own 600 s limit (`mutate.py`, `run.returncode is None`). The driver stops Silicon at 300 s (`pipeline.h:17`, `silicon.cpp:209`), so a run that reaches 600 s hung or crawled outside Silicon: front end, lowering or driver. That is a tool failure, not Z3 failing to decide. `run_tests.py`'s `time_limit_failure` excludes exactly this case ("The harness's own limit ..., a signal and a crash are False too").
- Do: return False when `returncode is None`; turn the first assertion of `test_the_harness_limit_is_a_time_limit_and_a_crash_is_not` round and rename it; correct the docstring ("or the harness's own").
- The rest holds: exit 0 is survived and exit 1 killed before `timed_out` is asked; `combine` puts failure, survived and killed above undecided; originals are never undecided; a signal, stdout text or a later stderr line stays a failure.
- Note: under load an `undecided` may be only slow. Run the listed ones once more on a quiet machine before the reading (207 mask ids at most).

**M2, should fix before the commit: `tests/README.md` is not updated.** It documents this tool: the operators (lines 975-987) lack `drop-marker` and `swap-marker`; the outcomes (lines 1107-1110) lack `undecided` and its rule.

**M3, blocking until done: the self-tests on the final text.** The only full `test_run_tests.py` log is red (3 failures, 08:52, before the mend). Needed: that suite green in one process with M-4's patch, and `test_mutate.py` again after M1.

**Question 1, the markers: settled as you have it.** Record 0042 (its N8, line 248) names "a dropped marker, `must_init` and `ref_to_uninit` swapped", and the record is about the three initialization markers. `uninit` only under `--strict-init` is right: without it the marker changes nothing (0042 item 3). *Alternative:* ownership markers too; no text asks for it.

**Question 2, a mask constant: settled as built** (fails closed). It is somewhat wider than question 49, which speaks of the mask positives, but the reason is the same, every id is listed, and no verdict changes. Unknown contexts (`case 1 | 2`, a shift beside it) fall back to tool failure. *Alternative:* the 25 mask tests only; it would leave the same time-outs in doc examples as failures.

**Question 4, the leak's mend: nothing against it.** `test_run_tests.py` is in M4.8's column (plan §2) and `run_tests.py` is untouched. The two `mock.patch.object` blocks restore the value through `addCleanup`. List it as a deviation and name it in the commit message.

## tests/memory in mutate.py: rightly left out
- Two uncapped windows are 2 x 8 h, at most 1,024 slot-hours at 64 jobs with nothing else running. The estimate is 1,016 +- 262, and lane F, doc and mask need the same nights. It does not fit.
- The open days do change the arithmetic: to 4 January 05:00 UTC there would be machine time. But the owner's word covers the mutation run only, and you are right not to stretch it. `tests/long` (883 slot-hours) comes first: it belongs to 2212's "whole corpus", so decide on the file `run-long` now.
- The larger cost is the reading: at `tests/scalar`'s rate (838 listed of 19,818), 141,567 mutants would leave roughly 6,000 survivors (my scaling, not measured).
- Log: "tests/memory not run through mutate.py: 1,016 +- 262 slot-hours, over 2212's two windows; reported to the owner, listed as not measured." No question is needed; say in the report that the open days could hold it if he wants it.

## Both commits
- Stage by path: `.codex/` and `AGENTS.md` are untracked and belong to neither commit. `internal/notes/m4.8-s2.md` goes with a documents commit.
- No Claude trailer in the message (CLAUDE.md), whatever a session's default attribution says.
- Before 21:00Z, copy the corrected `mutate.py` to the lane's `tree/`: the runner calls its `timed_out`.

## Checked
In the sources: all 11 files and the held pair, S20's eleven programs, V's logs (42 passed at 08:42, after the last edit of any file), `owed.md`, the diffs of `mutate.py`, `test_mutate.py` and `test_run_tests.py`, the mutate log (408 OK at 08:30, after the last edit), 0 removed ids in three lists, records 0027, 0042, 0064 and 0067, plan §2, §6 and §7, questions 49, 2209 and 2212.
From the reports, unverified: the lint over V's Viper, the 14 hand mutations, the slot-hour estimates, your reproduction of the `lists_pop.c` exit 3, the owner's words on 2346 (state log only).

## Needs
The outcome of the moved-written-atom program (F-Q2) and the two self-test runs (M3). None changes the answers above unless a run is red or that program verifies something wrong.
