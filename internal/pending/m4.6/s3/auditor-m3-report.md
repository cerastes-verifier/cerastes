# Soundness re-read M3 (the B1' repair of the directive classifier, two trees): report of the soundness-auditor

Round: 2026-12-16 23:03:51Z to about 23:22Z (inside the 25-minute box). Read and probe only; nothing edited outside
`build/m4.6/s3/auditor-m3/` (`cls/` harnesses, `p/` probes, `out/` outputs, `fz/` fuzz cases, `fuzz.py`). The advisor was not
called. No Silicon run except `cerastes --selftest` of the two frozen binaries (each under `setsid timeout 300`); no
process of mine is left (`ps` checked). [R] = read in code or output I produced this round; [I] = inferred.

## Verdict

**PASS** (0 blocking). 2 should-fix, 4 notes.

- The repair closes B1': x1's shape, its two `#elif` forms and its CRLF form get no exempt line, in both languages' readings.
- The repair cannot open anything: it only adds a path that clears every exempt line. Old and new classifier give
  byte-identical exempt lines for all 35,191 files of this machine's protected directories.
- The two trees' classifiers are identical outside the V2 block (lines 42, 44, 47, 49).
- One further constructed shape exists in which a line is exempt and the front end reads code (S1). It is not blocking by
  the briefing's bound: no protected file here holds it, and every run on it is refused by the front end's own error.

## What I reproduced

1. **Sources and binaries** [R]. Live `src/backend/macro_channel.cpp` and `src/driver/selftest.cpp` equal
   `refs/tmp/m4.6-s3-m3` (`diff -q`). `sha256sum` of `frozen/m3/{cerastes,cerastes-fe}` (`ccda8839...`, `1e893388...`) and
   `frozen/cm2/{cerastes,cerastes-fe}` (`66a84ab6...`, `c42a3686...`) equal their READMEs and the live builds
   (`build/`, `audit-cm/build/`). All four binaries hold `LineStart` symbols (`nm -C | grep -c LineStart`: 105 each), so
   the front end binary, which is where the classifier decides, has the repair.
2. **Self-tests** [R]. `frozen/m3/cerastes --selftest`: 277 checks passed, rc 0. `frozen/cm2/cerastes --selftest`: 264
   checks passed, rc 0 (`out/selftest-m3.txt`, `out/selftest-cm2.txt`).
3. **The two trees** [R]. `diff audit-cm/src/backend/macro_channel.cpp <m3 snapshot>`: lines 42, 44, 47, 49 only (the two
   V2 functions). The block from `struct ExemptLines` to the end of `classify_text` is identical. The 67 lines of
   `test_directive_classifier` are identical in both `selftest.cpp`.
4. **x1 is closed, and the self-test is not vacuous** [R]. Harnesses built from the two snapshots' classifier text
   (`cls/h_m2`, `cls/h_m3`: lines `struct ExemptLines` to `classify_text`, verbatim, plus a `main`):
   `p/x1.c` old `1 5`, new none. The new checks at `selftest.cpp:1309-1310` (line 5, and lines 1 and 3, not exempt) fail
   on the old classifier by that output.
5. **The `#elif` forms and CRLF** [R]. `p/x1e` (the exempt-looking line is `#elif 1 */ ; int MARK5;`), `p/x1f` (the skipped
   group is an `#elif 0` group), `p/x1crlf`: the front end (`frozen/m3/cerastes-fe.sh --c23 -E` and `--c++20 -E`) prints
   `; int MARK5;` with rc 0 and no diagnostic for all of them, so it reads code there. Old classifier: exempt at 7 (x1e) and
   6 (x1f). New classifier: no exempt line in any of them.
6. **The builder's claim that no protected file changed** [R]. My own list, not the builder's: `find -L` over
   `/usr/include`, `/usr/local/include`, `/usr/lib/gcc/x86_64-linux-gnu`, `/usr/lib/llvm-{18,21,22,23}` (paths under an
   `include`), the worktree's `include/`, `third_party/vlibc/{include,src}`, the vlibc clone's `include` and `src`, the
   library fixture and `audit-cm/include`: 35,191 files, 0 unreadable (`out/files.txt`). `cmp out/scan-m2.txt
   out/scan-m3.txt`: identical. 10,132 files have at least one exempt line, so the comparison is not empty.
7. **The repair is one-directional** [R, code]. The diff adds `starts.push_back` in `start_line` (`:253`, no effect on
   `lines`) and, in `classify_text`, the comparison and `r.exempt.assign(physical + 2U, false)` (`:493-496`). No statement
   sets an exempt flag that the old code left clear.
8. **Why agreement on line starts is enough for line-by-line mixtures** [R, code, then I]. `starts` gets one entry per
   logical line (`start_line` is the only place a line begins; no token crosses a newline outside the block and raw
   states, which are in the entry). A lenient-only splice followed by any character removes one entry, so the vectors
   differ in size and the file loses its exempt lines. A poisoned reading returns all false. So if the eight readings of
   a raw group agree, every logical line starts in the same state and ends in the next line's common state whichever of
   the eight reads it, and a mixture that picks a reading per logical line reaches the same states [I].
9. **Differential fuzz against the front end** [R]. `fuzz.py`: files built from the fragments of x1 (`0'1`, `'`, `/*`,
   `*/`, `/*/`, `"`, ...) in live text, skipped groups, `#define` and `#pragma` lines, ending in a marked `#if 1 */` or
   `#elif 1 */` line; a violation is: the classifier exempts the marked line, the front end's `-E` output holds its marker,
   rc 0. Two runs (seeds 4603 and 777), 1,500 and 9,264 cases, alternating C23 and C++20. The front end read code at the
   marked line in 281 and 1,837 cases. Old classifier: 2 and 69 violations. New classifier: 0 and 0.
10. **Within-line switches of the reading, searched for** [R]. 51 probes (`p/a*`, `b*`, `s*`, `t*`, both languages) with two
   quote-after-digit sites on one line, in which both whole-line readings open a comment and a first-separator,
   then-literal reading does not. The front end stayed in the comment (the warning "nested comment is not allowed" on the
   next line's `/*/`) for: a `#define` body with `0_'1`, `0'_`, `0'x`, `1u'1`, `.5'1`, `1.5f'1`; text after `#endif`,
   `#else`, `#ifdef`, `#ifndef`, `#undef`, `#include`, `#include_next`, `#elifdef`, `#elifndef`; `#pragma`, `#warning`,
   `#ident`; and, in a skipped group, a plain line, `# 0'1`, `#0'1`, `#define`, `#if`, `#ifdef`, `#elif` (not evaluated),
   `#include`, `#line`. `1e+'5`, `1.'5`, `0x'1` are the error "digit separator cannot appear here". One switch was found:
   S1.

## What I did not reproduce

- The builder's regeneration (11,336 `.vpr` identical), its 170 probes, `format.sh --check`, the VIR self-test: not run.
- macOS's SDK and other distributions: not determined (as in M2 and the builder's report).
- Whether `internal/decisions/0011-verify-driver.md` item 4 now says the readings are per file: not read.
- Nothing is shown end to end at a protected path: I cannot put a file there (as in Audits M and M2).

## Issues

### Blocking

None.

### Should fix

S1. **A reading switch inside one line: text after a false `#elif` expression.** `src/backend/macro_channel.cpp:470-496`
   (the comparison is of whole-line readings). `p/t0.c`:
   ```
   #if 0
   #elif 0 0'1 0'1 /* '
   #endif
   int q; /*/
   #if 1 */ ; int MARK5;
   ```
   The front end reads the first `0'1` live (a separator), reports the extra text, and skips the rest of line 2 as a
   skipped group's text (`'1 /* '` is a literal): no comment opens. Both whole-line readings open one. So the classifier
   has line 4's `/*/` close a comment and exempts line 5 (`cls/h_m3 p/t0.c`: `1 2 5`), and the front end has it open one and
   prints `; int MARK5;` from line 5 (`out/t0.c.E`, both languages).
   **Fail closed today:** line 2 is `error #14-D: extra text after expected end of preprocessing directive`, rc 2, in both
   languages. With `--diag_warning=14` it is a warning and rc 0, so that error is all that closes it. `cerastes verify`
   passes no EDG option through (`src/driver/verify_main.cpp:16`), and `#pragma diag_warning 14`, `diag_suppress 14` and
   `diag_remark 14` in the including file leave it an error (`p/t0m_*.c`, rc 2 each).
   **Reach here: none.** A variant of the classifier that reads the quotes of one logical line in four mixed patterns
   (first a separator and the rest literals, the reverse, alternating both ways; with and without the stray quote) agrees
   with the whole-line readings on every line start in all 35,191 files (`cls/h_mix`, `out/scan-mix.txt`: `mixdiff 0`;
   controls `p/mixctl.c` and `p/a0.c` are flagged).
   The only switch found among the forms of item 10; `#if 0` with extra text in live text (`p/t3`) did not show it.
   Fix, either: say in the record that the per-line argument rests on error 14 staying an error, and pin `#elif 0` with
   extra text as refused; or compare the mixed readings too (cost here: no file).
S2. **The self-test covers one of the three compared dimensions** [I, from the four added checks at
   `src/driver/selftest.cpp:1306-1313`]. All four use the digit separator. No check has two readings that differ only in
   the stray quote or only in the lenient splice and disagree on a line start, and none has x1's `#elif` or CRLF form. A
   change that compared the digit-separator readings alone would, as far as I can read, pass all 277. Not run as a mutant.

### Notes

1. **Cost of the repair, fail closed.** A protected file with a backslash, blanks, newline anywhere but its end, or with a
   quote that the readings carry across a line differently, now has no exempt line at all, where before only the lines
   after it were affected. None on this machine (item 6).
2. `LineStart.state` 2 (line comment) cannot occur: a line comment ends at the newline before `start_line` runs
   (`:284-290`). Harmless.
3. The raw-string reading is compared inside each group only (`:478`), as M2 asked. Not re-probed this round.
4. The front end probes used `frozen/m3`'s `cerastes-fe` only. The lexing they show is EDG's, which neither tree changes
   [I].
