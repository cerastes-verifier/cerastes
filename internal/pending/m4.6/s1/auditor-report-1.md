# Auditor report 1 (M4.6 session 1): scoped read of Commit R (snapshot refs/tmp/m4.6-s1-r = 05e65cf8)

Saved by the orchestrator from the soundness-auditor's hand-back (Fable, briefing `briefings/auditor-r.md`), 2026-12-16
~00:12 UTC. Verbatim below.

PASS (0 blocking; 2 should-fix, 5 notes)

Scope read: `git diff b646f329 refs/tmp/m4.6-s1-r` (snapshot 05e65cf8, 23 files, 45 lines each way), in `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6`. All four decisions were reached inside the time box. The advisor was not called. Nothing was written in the repository.

## Decisions

**1. No code token changed: confirmed.**
- `src/backend/encode.cpp`: I lexed both versions (comments stripped, string bodies masked). The code is identical: 40707 lines, 3285 string literals and 3761 comments on each side. Exactly 16 string literals and 6 comments differ, which accounts for the 22 lines.
- No new string collides with an existing one, and no code in `src/` or `scripts/` compares or searches for any changed text.
- The 21 test files: every line other than the `// Pins:` and `// Pre-registered` lines is byte-identical, with the same line counts. No `// expect:`, `// mode:` or `// twin:` line changed. The harness does not parse `Pins` or `Pre-registered` lines.
- `doc/modules/ROOT/pages/memory.adoc:2672`: prose in a bullet ("a string: M4.6" became "a string: M8"). No doc page quotes a changed message.

**2. Homes.** Every reworded line matches the rule (plan §1 "Not built", `internal/notes/s15.md`). The two should-fix items below are places where a user still reads a wrong home; neither misstates what is verified today.

**3. The open notes.**
- `encode.cpp:15138` is fail closed either way: one branch for `abk_constant || abk_temporary`, then `reject` and `return nullptr`, with tokens unchanged. Details in notes 3 to 5.

**4. Nothing changes a verdict, a Viper program or a position map.** Reproduced below.

## Blocking

None.

## Should fix

**1. `encode.cpp:814` and `:1229` still say "const objects come with M4.6" for forms whose home is S15.** These two lines were kept, not changed, but they are in F1's scope and now contradict lines this commit did change.
- The gates also catch a `const` row parameter (ruling 352) and a `const` array of structures or of pointers. Plan item 11 ("Everything else `const`: S15") and `s15.md` put all of these in S15.
- Evidence from the recorded output: `tests/memory/negative/array_rows_reject_const.c` prints "(a `const` array: const objects come with M4.6, decision 0059 item 2)" at L12, L17 and L22 in both modes. Its `Pins` line (line 6, reworded here) and the comment at `encode.cpp:658` (reworded here) now say S15.
- Evidence from my probe (frozen R build, `const_arrays.c`): `const struct pt gtab[2]`, a local `const struct pt a[2]` and `int *const ptrs[1]` each print "come with M4.6" at the declaration. The use `a[0].x` then prints the reworded `:24516` text, "a `const` array, S15". One program gets two homes.
- `internal/notes/s15.md` says "M4.6's Commit R makes each message name S15"; that is false for these forms.
- Fix: a string-only rewording in the style of `:16947` (for example "a `const` array of integers or characters: M4.6; any other `const` array: S15"), with the comment at `:1215-1216`. The alternative is to carry it into Part C's briefing, where this gate is split, and correct the `s15.md` sentence now.
- Not blocking: the rejection is unchanged and fail closed, and the row-parameter pin is on F3's "keep their lines" list.

**2. Three reworded rejections have no pinning test, so the proof cannot show them and Part C has no pin to flip or keep.** No recorded rejection output (3937 runs) prints any of them. I ran each by hand on the frozen R build (`untested_texts.c`):
- `encode.cpp:15138`: `const char *g = "glob";` at file scope prints "the address of a string literal (M4.6) or of a constant (S15)". Plan item 10 builds this form in Part C. F3 lists only `reject_string_literal_pointer.c`, which prints a different message ("a constant that is not an integer or a bool").
- `encode.cpp:28253`: `(const int *)malloc(sizeof(int))` prints the S15 text. `s15.md` says each form is "pinned" but names no test for this one.
- `encode.cpp:23963`: `(char[]){"abc"}` prints the M8 text. The edg-backend report calls this home a deviation from plan §1; plan line 518 says such a form is "pinned at once ... and listed as a deviation".
- Fix: test-mutator adds three pins in session 2, and the deviation is listed. This gap predates Commit R.

## Notes

3. **`encode.cpp:15138`, the "(S15)" half: home not determined.** No program I know reaches `abk_temporary` there, and `s15.md` does not list "the address of a temporary initialized to a constant". What would settle it: an `--il_display` dump showing `ck_address`/`abk_temporary` in a static initializer of a program that passes the type gates. A neutral label ("or of another constant") would avoid the promise.

4. **`encode.cpp:24044` not reached.** My two candidates, `sizeof((int[2]){1, 2})` and `int (*q)[2] = &(int[2]){1, 2}`, are refused earlier by other rules (`unsupported_type`). The site is fail closed (`reject`, `return nullptr`). "M8" alone agrees with the reworded comment at `:14019`.

5. **`encode.cpp:28253` and `:28464`** name a home only for the `const` half of "`const` or `volatile`". That shape predates this commit.

6. **`encode.cpp:16947`** ("a `const` array: M4.6; other `const` objects: S15") has the same imprecision as should-fix 1 for a `static const` array of structures. It can be fixed with it.

7. **The working tree moved after the snapshot.** `src/`, `tests/` and `doc/` still equal the snapshot. `internal/notes/m4.6.md` and `internal/questions.md` changed since, and `internal/decisions/0075-chars-and-strings.md` and `internal/pending/m4.6/` are untracked. I did not read any of these; the rule was taken from the plan and `s15.md`.

## Reproduced

- **Rejections record:** `cmp` of `build/m4.6/s1/base/rejections.txt` and `build/m4.6/s1/commit-r/rejections.txt` is identical (6048 lines).
- **Rejection texts:** I re-derived the diff independently from `base/rej-out` and `commit-r/rej-out` (3937 files each, all exit 2). 24 files and 40 lines differ, and every differing line is the base line with the 16 string substitutions applied; none is unexplained.
- **Viper and position maps:** `diff -rq base/vpr commit-r/vpr` shows 10738 `.vpr` and 10738 `.map` files byte-identical. Only `MANIFEST` (run id) and `.regen.lock` differ.
- **VIR self-test outputs:** `diff -rq base/selftest commit-r/selftest` shows no difference.
- **The frozen build is the reworded source:** `frozen/r/bin/cerastes` and `cerastes-fe` contain all 16 new strings and none of the old; the base binary is the reverse. `commit-r/encode-R.diff` equals the snapshot's `encode.cpp` diff.
- **One live spot check:** the frozen build on `tests/memory/negative/struct_array_reject_members.c` (c23) gives the same five messages as the recorded output.

## Not reproduced

- I did not re-run `rejections.py`, `rejtexts.py`, `regen_vpr.py` or the VIR self-test; I compared their outputs on disk.
- I did not run `format.sh --check` or `run_tests.py --check-headers`. The byte comparison of the test files covers what the header check would show.

## Scratch left

In `/tmp/claude-1000/s/527576843222/scratchpad/`: `lex.py`, `binstr.py`, `rejcmp.py`, `encode.base.cpp`, `encode.r.cpp`, `probe/const_arrays.c`, `probe/untested_texts.c`.
