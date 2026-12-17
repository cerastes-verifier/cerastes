# Briefing: test-mutator-v2b (a fresh test-mutator; V2's ten new unkilled mutation groups)

Read first: `build/m4.6/s4/briefings/common.md` (rules for every agent; they all apply), then this file.

## Goal and why
Commit 4 (Part V's V2: vlibc's own sources verified, record 0075 item 15) is the next commit. Record 0067 item 10
says: "Only the groups whose row shape is NEW with the part ... and that no test kills are closed before the part's
commit, by a twin or by a stated reason". The previous test-mutator (test-mutator-v2, now finished) ran
`viper_mutate.py` over V2's 17 `expect: error` tests and found **10 NEW unkilled groups**. Your job: close each of
the ten, by a twin that kills it or by a stated reason, **in one bounded round of about 75 minutes** (start to report).
Anything not closed by then gets a stated reason or "open, not closed" and goes on the handoff; say which.

## Read (in this order)
- `build/m4.6/s4/test-mutator-v2-report-2.md` (all, short), especially §4 (the ten groups and a proposal).
- `build/m4.6/s4/test-mutator-v2/owed.md` (the ten rows, each with an example test, Viper line and C line),
  `owed.log`, `mutate.jsonl` (the raw results: each mutant's class, row, line and outcome), `mutate.log`.
- `build/m4.6/s4/test-mutator-v2-state.md` (the commands the previous agent used: copy them).
- `scripts/viper_mutate.py`'s header (lines 1-40: what each class does; `--new-vs`, `--vpr-dir`, `--jobs`).
- The tests named in owed.md under `tests/vlibc/negative/` and the positive `tests/vlibc/string_src.c`; vlibc's
  header contracts in the clone (`git -C /home/mborland/Documents/cerastes/vlibc show HEAD:include/vlibc/string.h`).

## Step 1: classify each of the ten groups first (no Silicon), and write the table into your report
For each group, read the mutated row and the base run's errors, and say which of these it is, with the evidence:
- **(E) equivalent:** the mutant cannot change any program's outcome. Example to check, not to assume: a bound
  `(q0 - offset_of(p)) <= 18446744073709551615` (the `size_t` range guard) widened by one admits only an index past
  every object's size, and the row's body is guarded again by `(q0 - offset) < n`. Say it only if the row's text shows
  it.
- **(F) the row already fails in that twin's base run:** the twin's designed error IS this row (for example the
  contract's postcondition at the return), so weakening or strengthening it cannot change that twin's error set; such
  a row is killed only by a test in which the row passes (the positive `string_src.c`, outside the run's scope, or a
  twin with another fault). Check this against `mutate.jsonl`'s base errors.
- **(U) unexercised:** no test makes the row decide anything. Only these need a twin.

## Step 2: twins, only for what needs one
- For a (U) group, or an (F) group whose kill by a positive or other twin is cheap: write a twin under
  `tests/vlibc/negative/string_src_*.c` in the existing pattern (`// twin: tests/vlibc/string_src.c`, `// mode: c23`,
  `// c-only:`, `// verify-options: --cerastes_verify_selftest=vlibc_source_fixture`, a `Pins:` line saying which
  group it closes). One error at one line for one cause.
- The previous agent's proposals are **unconfirmed**: (a) a memset invariant twin with its upper bound widened. As
  worded it widens only the invariant's bound and leaves the loop guard alone, so the store stays in range and the
  twin may fail somewhere else or not at all. (b) A memcpy copying `n + 1` bytes (a `permission` error at the store).
  If Silicon stops that path at the store, the postcondition row after it is never reached, so the twin may not kill
  the postcondition groups. **Confirm what a twin kills before relying on it:** first run it alone through the
  regeneration hook (no Silicon) to see its Viper contains the row, then one `run_tests.py` run (ask the orchestrator
  first: one runner in the session; it is free now), then `viper_mutate.py` on the new twins only (own `--vpr-dir`
  under `build/m4.6/s4/test-mutator-v2b/`, `--jobs 3`), then the newness table again over the old 17 plus the new
  twins (`--new-vs build/m4.6/s4/base/vpr`) to show which of the ten are now killed.
- A new test's `expect:` line may be corrected after its first run with the reason in its header (question 160).
  Never edit an existing test's `expect:` line.

## Step 3: one comment fix (an existing file you own for this)
`tests/vlibc/negative/string_src_forms_const_conversion.c` line 7 (its `Pins:` line) still says "the must_init promise
of __dest is then not kept at the return"; after the question-160 correction its errors are `invariant-preserved` and
`uninitialized` at L20 and none at the return. Fix that comment to match its header (do not touch lines 1-6).

## Files you own
New files `tests/vlibc/negative/string_src_*.c` that you create; line 7 of
`tests/vlibc/negative/string_src_forms_const_conversion.c`; everything under `build/m4.6/s4/test-mutator-v2b/`.
Nothing else (no `src/`, no `scripts/`, no other test).

## Binary
`build/cerastes` is the final V2 binary (cmp-equal to `build/m4.6/s4/frozen/v2d/`). Do not build. No fix is queued.

## Share and processes
At most 4 verifier runs at once (the mutation lane `--jobs 3` plus one probe). Nothing else heavy runs now. Run
direct Silicon under `setsid timeout`. Stop everything you start; after a timeout, kill the process group and check
`ps` for its z3/java.

## Report
`build/m4.6/s4/test-mutator-v2b-report-1.md`, outcome first: the ten-group table (group, class E/F/U or killed by
twin X, the evidence [R]/[I], one sentence of stated reason for each one not killed); the twins written with their
first-run results and any question-160 corrections; the mutation numbers; the comment fix; processes stopped. State
file `build/m4.6/s4/test-mutator-v2b-state.md`. Hand back briefly with the report's path.
