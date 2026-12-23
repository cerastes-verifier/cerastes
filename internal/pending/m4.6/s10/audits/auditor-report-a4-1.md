# auditor-a4 report 1 (M4.6 session 10): re-read scoped to c7's diff, snapshot 5d1c5e2b, build c7

Marks: [R] read in code or produced by a command this session; [I] inferred. W = the m4.6 worktree, S = W/build/m4.6/s10,
A = S/audit-a4 (A/build/cerastes has the sha256 of S/frozen/c7/cerastes; `sha256sum -c` of frozen/c7 OK [R]).
P = /tmp/claude-1000/s/010937932428/scratchpad/a4 (every probe and this report; runner P/bin/run.sh = A3's, pointed at
frozen/c7; nothing written in the repository, so no state file under S: copy this file if you want it there).
The audited diff: S/edg-backend-667b/c7-vs-snapC.diff is byte-identical to `git diff snapC snapD -- src/` [R].
Probes: frozen binaries with --cerastes_verify_selftest=silicon_timeout, one at a time; REACHED-VIPER = every gate let
the program through. Full verifier runs: 2 of 3, both on c7. Wall clock 22:47Z to 23:01Z. Advisor never called.
No process of mine is left [R: ps].

## VERDICT: PASS WITH SHOULD-FIX

**Blocking list: empty.** No item that c7 (or the session) newly caused was found. Both A3 items that c7 was to fix
are fixed on c7 for every program I ran. Three should-fix items (tests, records), one of them an invariant-2 gap
that must close before the commit; one residual form the orchestrator should read (N1).

## 1. Job 1: A3's programs on c7 [R, hook, all rc=2 "stopped" unless said]
- p/q06_cmdline_body.c with -D"$(cat p/def_a.txt)" (`X=DROP(0$'"') __OPTIMIZE__`): refused, 1 x
  preprocessor_scan_incomplete, no position ("the replacement list of the macro "X", defined on the command line,
  cannot be read exactly: a quote after the number at line 1, which holds `$` ..."). Control def_a_ctl: 2 x
  config_macro_read (no position; line 3), as before.
- p/q06k_counter_body.c with def_k.txt: refused, 1 x preprocessor_scan_incomplete. Control def_k_ctl:
  preprocessor_state_change, line 3, as before.
- The def_e shape (q06 with def_e.txt) and def_ek (q06k): refused, preprocessor_scan_incomplete, both.
- inc/i3_times_gate.c: refused, config_macro_read, line 5 (`__OPTIMIZE__` formed from "__OPTI", "MIZE__"); inc/i3g_gate_open.c:
  refused, line 6; i3c_control.c: refused, line 5; i3.cpp (C++20): refused, line 5.
- Mine, same two fixes: P/n/h1_header_body.c (the body in a user header's `#define`): 2 x preprocessor_scan_incomplete
  (h1.h line 1 for the file's text, h1.h line 2 for the `#define`); q06 with a number holding a UCN (`0\u00e9'"'`,
  n/def_ucn.txt) and a real UTF-8 byte pair (n/def_utf8.txt): refused; P/n/i6_cmdline_gate.c with
  -D"$(cat n/def_y.txt)" (`Y=×__CONCAT(__OPTI, MIZE__)`, the gate form in a command-line body): **c6 REACHED-VIPER,
  c7 refused** (config_macro_read, line 5).
- Accepting controls (the refusals are not blanket): P/n/i8_gate_control_accept.c (`×__CONCAT(SE, EN)`, gate open, no
  listed name formed): REACHED-VIPER; q06 with `X=DROP(0$ '"') 0` (n/def_ok.txt, readable, no listed name): **full run:
  verified, rc 0**.

## 2. Job 2: does c7 open a new accepting path? None found.
(a) **A macro text the reader cannot read that c7 still reads partly: none** [R]. The one call
(annotation_checks.cpp:2142) keeps the verdict; no `(void)pp_` is left in src/backend; pp_identifiers's `ok` is the
AND of the four readings (pp_scan.cpp:939-947), so one failing reading fails the text; the reader has two failure
returns (pp_scan.cpp:568 the quote, :676 an unterminated raw string) and both set `unreadable`;
report_unreadable_macros (:2204-2217) has no filter by origin, use or file; it runs in check_preprocessor_operators
(:2444), which check_annotations calls unconditionally (:5435). The base also discarded the verdict (6e27aaf7,
annotation_checks.cpp:2133) with only the raw-string failure in its reader, so that reason is older than the session
and c7 closes it too. Note: the second call (:2780, the config scan) can never add a report in verify mode [I]: the
last gate runs only when nothing was reported, and :2444 saw the same list earlier. "Both channels" is one effective
site. A system file's macro: by code only (I cannot make a system header without writing in the repository).
(b) **A raw run split that loses a name: none** [R]. The unsplit run is pushed as before (pp_scan.cpp:1027); the
pieces are added (:1030-1047); the two consumers (raw_names :2881-2884, raw_body :2161-2164, used at :2953 and :2978)
are sets and any_of, so more names only open the gate. A UCN glued before the macro (`\u00D7__CONCAT(..)`,
P/n/u1_ucn_gate.c): the front end does not expand it (error #1696 names the unexpanded text): not a hole [R].
(c) **A refusal an existing program would now hit:** S/edg-backend-base-report-7.md did not exist at 22:59Z (its
regeneration on c7 was running at 22:52Z): **not read**. Read instead [R]: in the implementer's diff5c (994 tests)
the only c7 output that holds preprocessor_scan_incomplete is the new config_read_hidden_direct_dollar_number.c. Mine
[R]: only 4 files under tests/ and doc examples hold a byte from 0x80 (2 with one glued to an identifier character:
tests/annotations/negative/ghost_e_global.c, tests/memory/negative/ptr_spec_order_members_wrong.c): c6 and c7 outputs
identical for the 4 in C23 and for those 2 in C++20 (P/hb/); third_party/vlibc and include/ hold no such byte; a C
unit with 33 system headers and a C++20 unit with 34 library headers (P/sys/) reach Viper on c7, so none of their
macros is unreadable.

## 3. Job 3: the records' sentences on the two items
- 0074 item 18's amendment (lines 627-629): "... and so is a macro's replacement text (of the command line or a
  verified file) that the reader cannot read, which before was read up to the failure": **true of the code** for the
  command line and a verified file [R, section 1]; the code refuses every origin, which the parenthesis understates (S2).
- 0074's open list, B2 ("a non-identifier UTF-8 character glued to a name (inside a computed `#include`) is part of the
  reader's identifier and not of the front end's"): true on c7 [R: N1].
- 0011 item 4 (b), the gate (lines 187-193): describes c6. It does **not** say that a run is also looked up split at
  the bytes from 0x80, which is what c7 built: incomplete, not false (S2).
- 0011 lines 202-203 ("A macro of the command line whose replacement list holds a listed or a tainted name is refused
  with no position, used or not"): holds again for A3's B1 body (refused, no position, by the other tag) [R].

## 4. Should fix
- **S1 (invariant 2; before the commit). Neither c7 fix has an end-to-end must-fail pin, and the B1 self-test checks
  are vacuous for the fix.** The two new `pp_identifiers` checks (selftest.cpp:1565-1577) test the reader's return
  value, which was already false on c6: pp_scan.cpp of snapshot C has the same three `return false` lines, and c7's
  diff touches pp_scan.cpp only in pp_raw_scan [R]. Reverting :2142-2146 to `(void)` or deleting :2444 fails no check
  and no test. No file under tests/ or the doc examples holds U+00D7, an unreadable `-D` body or the new message
  [R: grep, snapshot and worktree at 22:59Z]. The pp_raw_scan check does pin the split, at the scan only. Pins that
  exist as probes: q06 + def_a, q06k + def_k, h1 (two errors, see N3), i3_times_gate.c and i6 (each needs its fixture
  header; a command-line macro's error has no position).
- **S2 (records and doc).** (i) 0011's gate sentence: add the split at bytes from 0x80. (ii) 0074 lines 628-629 and
  verifying.adoc ("a macro (yours or one given with `-D`)"): the code refuses a macro of any origin. (iii) see N1 for
  the B2 sentence.
- **S3.** annotation_checks.cpp:2746 says of scan_config_macro_text "nothing is reported here": false (:2780, :2864, :2874).

## 5. Notes
- **N1. A third form of the stated B2 residual: a non-identifier UTF-8 character glued to a PIECE of a formed name.**
  P/n/i5_piece_glued.c: `#include <sys/cdefs.h>`, `#include XSTR(+__CONCAT(×__OPTI, MIZE__).h)`, files `+×__OPTIMIZE__.h`
  (`#define SEEN 0`) and `+×1.h` (`#define SEEN 1`), `ensures r == 0`, `return SEEN;`. **c7, full run: verified, rc 0**
  [R]; gcc-16 and clang-21 (-std=c23): -O0 `return 0;`, -O2 `return 1;` [R]. c6 and the base: REACHED-VIPER [R]. The
  gate is open in ASCII here, so c7's split plays no part; the reader's piece is `×__OPTI`, and the pool cannot spell the
  name. `__COUNTER__` twin P/n/i7_piece_counter.c: base and c7 REACHED-VIPER [R]. **Not caused by c7; same cause and
  vehicle as the B2 residual that question 677 and both records state** (the reader's identifiers; 0011 lines 172-174
  and 191-193 cover it by wording), so I do not count it as "another item this session caused". A3's list did not
  hold this form, and "the gate form is fixed" must not be read as "the formed-name route is closed for high bytes":
  c7 covers the pasting macro's name only. The records' "glued to a name" could say "or to a piece of one".
- N2. c7 changed an existing driver self-test expectation (selftest.cpp:1551, `t@2:6` added): the split's direct
  consequence, additive; whether it was pre-registered: not determined.
- N3. A macro of a verified file gives two errors for one cause (the file's text at the file's line 1, the `#define`
  at its line), and the message's "the number at line 1" counts lines inside the macro text, not the file's.
- N4. With a byte from 0x80 in a `-D` body the front end warns #870-D and reads other characters than the natives
  (it looked for `\u00c3?__OPTIMIZE__.h`): refused on c7 for the gate form (i6); the direct form there is B2's
  residual. Not followed further.
- N5. scripts/test_run_tests.py in the worktree changed at 22:58:53Z, during my run: not by me (I wrote only under P).
  `git status` fails in A (third_party/edg is a symbolic link there).

## 6. Not checked
run_tests.py, check.sh, the driver self-test count (613: not re-run), the format check, the doc build; macOS; the
full differential on c7 (report 7 absent); a system file's unreadable macro (code only); an unterminated raw string
in a macro text (code only, no probe); the six new tests whose headers changed between snapshots C and D (not c7's
src diff); natives for i6 and i7; A3's open items (B2's direct form, B3, B4, X1, X2: out of scope by the briefing).
