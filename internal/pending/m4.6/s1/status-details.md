# M4.6 session 1: details of the status entry

**Expectation corrections.** E1 no global or `static` twin of `array_reject_string_array.c` exists; E2 no `static
const` array pin; E3 no character-target bare `malloc`/`calloc` pin. `char s[3] = "abc"` is silent at `-Wall`, so
it is accepted with a must-fail twin only. S61: `memcpy`'s invariant needs 0042's flag row; the call's "some element
is 0" row needs a ground term (a user `check` after `strcpy` or `memset`); a recursive lemma over ranges lends half.

**Tests run** (all in the plan's budget except D5's probe and D7's lint run). Bootstrap; the baseline; P93's probes
(C23, C++20); S61's 72 fixtures and its scratch runs, one Silicon at a time; `run_tests.py --check-headers` twice
(9,385/9,385); `test_lint_viper.py` (three classes, 123 OK); Commit R's proof twice (frozen builds r and r2);
`build_docs.sh` and both doc-example checks (clean); D5's probe; the auditors' probes on the frozen builds; the full
check at `d27523d1` on the box, 00:23 to 02:41 UTC, exit 0: 26,522 passed, 0 failed, 12 skipped; 9,385 headers;
lint 10,738; self-test 4,441 + 1,162, 0 problems; 494 doc examples; long tier ran (`edg-backend-report-8.md`). The
close commit after it changes documents only.

**P93's facts.** Literal value sites are identifiable, and `"abc"[1]` is not folded; EDG holds bytes unsigned; C's
too-long initializer is warning #1828 (refused through the driver: question 599); glibc declares the six plainly,
fortify is inactive, no driver change; macOS needs `(memcpy)`, `(memset)`, `(strcpy)`. Findings: F1 (a two-class
`cerastes_forall` over characters refused in a loop invariant: item 1's exception, which amends 0061's table and
relaxes question 261: 598), F3 (C++ needs a cast in a helper argument), F6 (`__func__`: deviation D2).

**Start-up reading:** about 105 KB (the plan 48, the handoff 14, `notes/m4.6.md` 8, three sections of the spike
about 12, the record items and the questions block about 20), besides `CLAUDE.md` and the agent file (14 KB).

