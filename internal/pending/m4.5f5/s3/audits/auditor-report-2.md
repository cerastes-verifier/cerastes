# Re-read I1b (M4.5f5 session 3): the fix to item 1 (545e5da5 against 97fe0139, base 4227350b)
(saved by the orchestrator from the auditor's hand-back, in substance; probes in
/tmp/claude-1000/s/204128943183/scratchpad/rr-i1b/)

## Verdict
No blocking issue and no should-fix that holds the commit: the peel and the item-11 skip apply only where the base
built the `macro_site` wrapper; both regressions of I1's issue 1 are gone. One cheap should-fix, four notes. About 30
minutes (two Silicon runs overlapped the test-mutator's run_tests.py for 60-70 s, 8 java, then killed; after that only
the regeneration hook, no Silicon).

## Answers
(1) macro_site_applies is the wrap condition (macro_node's first test without the macro_void_call clause; the
negation of macro_site's position test), with the x == nullptr clause not mirrored (note 2); non-peeled calls take the
base's path. Byte-for-byte evidence: p1a.c (Silicon verified on both), p2.c/p2b.c with -D, n1.c, n6.c identical to
base; the whole regeneration base vs i1b 9638 .vpr + .map identical; rejections: 0 base lines removed or changed, 22
added. (2) The new peel set is a subset of I1's; i1 vs i1b on the predecessor's peeled probes identical .vpr (b_new
line 18 `ID(nop(-1))` back to the base's column); refused probes identical across base, i1, i1b; p1.c equals base;
n10_m.c, n11.c equal their hand-expanded forms. (3) The six tests right: the four pins' rows on base and i1b; each
guards `top`; the positive and leak twin byte-identical to base's Viper.

## Issues
1. Should fix (cheap): encode.cpp:16843 ("The one test of macro_site and of item 1's peel") and encoding.md:1768
   ("the test macro_site shares") are not true as written: macro_site keeps its own copy of the position test
   (16860-16865), expr its own first half (16896-16897). Fix: macro_site returns x when !macro_site_applies(e)
   (neutral), or reword. Nothing can test the command-line half (-D is not a verify-option).
2. Note: where the base's own encoding of the call failed, the base printed one error, not two; i1b peels there too
   with the same single error (p1.c DISPOSE_LEFT, n5.c); the comment at 31261 ("the base's two errors") is not
   literal for these.
3. Note: the peel is not limited to "a macro's body" (16842, encoding.md:1766): a call written as a macro argument
   on a later line than the invocation's first (`ID(` / `nop(-1));`, n4.c) was wrapped by the base and is peeled,
   reported at the `ID(` line; `ID(tree_dispose(t->left));` verifies on one line and is refused split across lines
   (n5.c), as the base refused it: fail closed, not a regression.
4. Note: the tk_void half of macro_void is unpinned (`VAL(-1);` would be peeled if dropped: reporting, not
   soundness); the command-line macro has no test (issue 1).
5. Note: tests/memory/own_tree_dispose_macro_arg.c:4 says "the front end's position wrapper" (it is the encoder's
   ReportAt); line 5 says "verifies in both modes" twice.

## Not run
run_tests.py (as instructed); Silicon on i1b except p1a.c (n11.c must fail, n10_m.c verify, n4.c fail at 9, the twin's
leak @ L33: by Viper identity only); a system-header macro (by reading); self-test, lint, mutants, format.
