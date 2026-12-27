# Counsel, checkpoint before Commit 3 (Part C, structure copies), 2026-12-26, 23:45 to 23:49 New York

**Verdict: proceed after the changes.** No blocking finding in source, tests or `expect:` lines; nothing unsound. Before the cut: the running items green, and findings 1 to 4 (text and copied files). Findings 5 to 7 are small, same edit. One matter goes to the owner with corrected facts (finding 1); it does not hold the commit.

## Before the cut

**Running items (blocking until green).**
- Audit CL: no report on disk yet, and the commit message already states its result.
- The battery's copy rows: `battery-copy.log` was still empty after 47 minutes (it prints only at the end). The plan's section 7 asks for the battery before a commit that changes the lint, and lint-owner report 5 says no verdict exists.
- The assembled proof on `refs/tmp/e1f-s1-f1` (its src, scripts and tests equal W's). It must include what nobody has run for the final form: the whole regeneration (il-analyst report 5: "Not run"), `unleast.py` against Commit 2's Viper, the rejections, the lint over p2's new emissions, docs. **If an old program changes, it goes through Silicon on both binaries (plan section 4).**

**1. Should fix, before the cut: record 0081 item 5 states a measurement that was not made, and 1919 omits one that was.**
- The record gives "`reads(*s) && owns(*d)`, `*d = *s`: 24 s against 117 s or none". That program (`auditor-c/u/u2_one.c`) also holds `owns(*e)`: three atoms.
- The plain form, `owns(*d) && reads(*s)`, `*d = *s`, was measured INSIDE the rule: T-C's `copy_forms` 10.1 / 12.0 s; the correct test 4.2 / 5.1 and 4.8 / 5.0 s; its false-check twin 4.5 / 9.6 and 4.3 / 6.6 s, limits 16.7 and 16.4 (`test-mutator-e/times-table.txt`). That twin's check is an easy one (`d->n == 0`); the slow programs compare two array elements. So the plain form with a hard check is unmeasured.
- A global source beside `owns(*x)` was also inside (17.0, 12.2 / 16.6, 16.3 s) and also loses the statement.
- The pin's header repeats the claim for "a WRONG program of this shape".

Record item 5, replace "A wrong program of that shape is answered ... and takes the statement." by:
> Measured over the rule: `t = *s` beside `owns(*e)` (12 s against 36 s) or `reads(*x)` (6 s, none in 200 s); `*d = *s` with a third atom, `owns(*e)` (24 s against 117 s or none) or `reads(*x)` (19 s against 108 s). The condition is wider than these: `*d = *s` with `owns(*d) && reads(*s)` alone (4.5 s against 9.6 s with an easy false check) and a global source beside one cell (17 s against 17 s) were inside the rule and keep the first slot too. A local or allocated source beside one atom is inside (46 s against 50 s) and takes the statement. An element atom `owns(p[i])` and an owned string count as atoms.

`struct_array_copy_after_keep_pointer_pin.c`, replace "Why: ..." by (comment only):
> Why: with the least there, Silicon answers wrong programs that hold a second atom beside the source 3 to 6 times later or not at all; the condition counts atoms and so takes this form with it

**2. Should fix, before the cut: 1919 is not yet fair to the owner.** He cannot choose (b) from it: it does not say that the commonest form verifies in 5 s under (b), nor that (a) refuses forms measured fast. Replace from "as soon as" up to "**(c)**" by:
> as soon as the function's `requires` names one more object of the element type, read or owned, in most forms measured: `t = *s` beside `owns(*e)`, 12 s before, 36 s with the statement; `t = *s` beside `reads(*x)` of one `int`, 6 s before, none in 200 s; `*d = *s` under `reads(*s) && owns(*d) && owns(*e)`, 24 s before, 117 s or none in 80 s. **Not slow where measured, and still switched off by (a):** plain `*d = *s` under `reads(*s) && owns(*d)` (the correct program 5 s; one wrong program 4.5 s before, 9.6 s with the statement, its false check an easy one), and a global source beside one object. Options: **(a)** the first slot wherever `requires` holds two atoms of the element type, so plain `*d = *s` into an owned structure keeps its false alarm (the default, **built**; simple, consistent with 1917, wider than the measurements); **(b)** the statement stands in all of these, `*d = *s` verifies, and "did not finish" on such wrong programs is accepted and stated on the Memory page; two read ranges or two read objects still keep the first slot (1917) (built and audited: `internal/pending/m4.5e1f/s1/partc.patch`, with three tests); **(d)** as (a), but the atom of the copy's own destination is not counted: plain `*d = *s` verifies, every form measured slow stays off (named by counsel afterwards; not built, not among the options he was sent);

**3. Should fix, before the cut: cited files are not in the repository.** `internal/pending/m4.5e1f/s1/` holds only `counsel-report-1.md` and `s1-time.md`. `m8.md` cites `test-mutator-e-report-2.md` there, and 1919 needs `auditor-report-C.md`, `il-analyst-report-5.md`, and `il-analyst-5/partc.patch` with the three p1 tests (`test-mutator-e/before-1919/`). Otherwise (b) is lost with the cleanup. This commit is a split point.

**4. Should fix: `scripts/testdata/least/README.md` says `copy.vpr` "is the Part C encoder's output".** Since 1919 (a) it is not: `f` in `copy.c` holds `owns(*d) && reads(*s)`, so the encoder now writes no statement there. Replace the sentence by:
> `copy.vpr` and `copy.vpr.map` were emitted before question 1919 narrowed the rule: the encoder now takes the first slot in `f` (two atoms of the element type). They stay as the lint's fixture, whose rule does not depend on that choice.

**5. Note: the Memory page.** "one more object ... beside the source ..., so for `*d = *s`" is wrong for a local source beside one object and for `*d = *s` into a local or heap object; both verify. Replace "for a structure copy already where ... so for `*d = *s`." by:
> for a structure copy already where the `requires` names two objects or ranges of that type, read or owned, the source included (an owned range is not counted): so for `*d = *s` where it names both `*d` and `*s`.

**6. Note: other places in the documents.**
- 0081 "Not built" lacks this limit. Add: "**A structure copy in a function whose `requires` holds two atoms of the copied field** (1919): the first slot stays; pinned, `struct_array_copy_after_keep_pointer_pin.c`; `m8.md`."
- 0081 Status: add "Amended with Commit 3: item 5's time rule (question 1919)."
- 0081 T-C: add "`*d = *s` between two parameters passed too; question 1919 switches it off."
- 0081 item 7 (5), "the same way", is too loose. Use: "(5) A copy's statements are read as one exact shape: two, value then flag, over `[0, N)` of one bound source slot, bound as `(lm_v < lm_d) ? lm_v : lm_d`, before the trusted `copy_arr_<t>(D, B, N, rd)`; `array_copy_call_problem` then reads the view."
- `encoding.md` 1428: after "the source's first-slot amount" add "(after a keeping call the least over the member: record 0081 item 5)".
- 0063 item 13 is right.

**7. Note: the commit message** claims both twins "per shape of copy". `*d = *s` with the statement (`..._pointer_local.c`) has a false-check twin only; `..._pointer_gone.c` now tests the first slot. Say so: "(`*d = *s` into a local or heap object: the false-check twin only)". The plan's acceptance asks for both, so list it as a deviation or add the twin. No Claude trailer: right.

## The four questions

**(1) Stale evidence: none for the code.** W's `src`, `tests` and `scripts` equal cp-wt's at 23:45 and f1's now. All 1,723 checksums in `lintfinal3.sha` match W's files; the edits (22:56) predate the runs (23:00). The three suites are green, `lint_mutate` at 04:47:08Z, "files unchanged". p2 is cp-wt's binary by checksum, built after the last edit of `lower.cpp`. The self-test on f1's build: 5,570 cases, 1,717 rejections, 0 problems; W's floors say the same. Older evidence rests on p1 (Audit C, 13 test files, the lint over the copy tests); by the reports the 13 emit the same bytes on p2. Audit C did not see `many_field_atoms`; I read it: it only chooses between two sound texts.

**(2) Documents:** findings 1 to 6. `m8.md` is right apart from the missing file.

**(3) 1919 (a).** Fails closed. By the log it was asked by push and in text at 04:07Z, unanswered at 04:22Z, built and logged. It is the plan's answer (section 5, T-S row 4) for the forms measured over the rule; for plain `*d = *s` and the global source it goes further than the plan's table. That was in the question he was sent, so the default stands, but the narrowing of 1900 is his: **1919 with (d) goes to him as open at the close**, not only as settled for review. Commit 3 keeps its consumer: the plan's acceptance is "the copy verifies after a keeping call", met by `t = *s`, nested members, a global source, all cell kinds, and `*d = *s` into a local or heap object.

**(4) Cheaper now than after the merge:**
- **While p1 and d2 are frozen, four runs (section 5 covers them):** `reads(*s) && owns(*d)`; `keep_slot(&s->a[0]); *d = *s; CHECK(d->a[3] == s->a[2]);`, c23, twice each. Over the rule: (a) is right for this form too, and (d) falls. Inside: (d) is worth its small change on the owner's word. Put the numbers in 1919.
- **Four runs, d2 and p2: a read-only block beside the source.** Both time rules count `requires` atoms only, so a function that uses `static const int K[4]` still takes the statement, though `*s` may be that block to Silicon. `reads(*s)`; `keep_slot(&s->a[0]); struct B t = *s; CHECK(t.a[3] == K[2]);`. I found no measurement of it for calls or copies. It is time only, fails closed, and does not hold Commit 3. If it is over the rule, the fix is code in `lower.cpp`, so it must come before the full check; `main` adds `const` scalars and structures to these blocks.
- **For Merge M:** a `const` structure as a copy's source becomes possible with `main`. `may_be_read_only_place` sends it to the first slot (fail closed), but no case of ours drives it: add one to the merged self-test.
- Keep S/frozen/p1, d2 and p2 until these are done.

## Checked
Read: the diffs of `lower.cpp`, `lint_viper.py` and the documents; the new pins and positives; Audit C and its slow programs; the time tables; the reports named. The tests' diff only adds files: no existing `expect:` line, golden or self-test case changes. The copy's `inhale` comes from the one existing printer.
Taken from reports: Silicon's outputs and times, the smoke probes, that the push was sent. I read the lint for scope only; its soundness is Audit CL's.

## Needs
Audit CL, the battery's summary line, f1's proof. If they are green with nothing unsound, and 1 to 4 are in, commit without a second call to me. After the text edits repeat the docs build and `--check-headers`; f1 and the commit may then differ only in `.md`, `.adoc`, files under `internal/pending/`, and the pin's comment.
