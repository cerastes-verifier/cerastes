# Re-read I1 (M4.5f5 session 3): item 1, a void call through a function-like macro (SNAP 97fe0139 against 4227350b)
(saved by the orchestrator from the auditor's hand-back, in substance; probes in
/tmp/claude-1000/s/204128943183/scratchpad/rr-i1/)

## Verdict
No blocking issue: no way found for a wrong program to verify through the peel. One should-fix (a decision): the fix
also refuses two kinds of program the base accepted. About 14 of 30 minutes.

## Issues
1. Should fix: two shapes the base accepted are now refused (encode.cpp:31252-31263: `macro_void` is true for every
   void top-level call with !written_outside_macros(e), and the `else if (top)` keeps all of them out of item11_calls,
   a set larger than the calls the base refused). (a) A void call written as a macro argument on the invocation's
   line: `#define ID(x) x`, `ID(tree_dispose(t->left));` (the base did not wrap it: macro_site returns the node
   unwrapped when both positions are on one line, encode.cpp:16843-16859): base verified rc 0 both modes, snapshot
   rc 2 unsupported_expression at the invocation (p1a.c). (b) A macro defined on the command line,
   -D'CDISPOSE(t)=tree_dispose(t)', `CDISPOSE(t->left);` (orig_seq == 0): base accepted, snapshot rejected (p2.c);
   the non-item-11 form -D'CNOP(x)=nop(x)' byte-identical (p2b.c). Fail closed; settle: pin both refused with a line
   in the record, or limit the item-11 skip to the calls the base wrapped.
2. Should fix (cheap): the "nothing else" half of the peel has no test (a widening of macro_void, dropping `top` or
   the tk_void test, passes the suite). Suggested pins: `(void)NOP(1);`, `NOP(1), NOP(2);`, `c ? NOP(1) : NOP(2);`,
   `for (...; NOP(i))`.
3. Note: shapes the peel also takes are unpinned (object-like, nested macro, parenthesized body, do-while(0),
   multi-statement body, header macro, multi-line invocation, CALLF(f, a), namespace-qualified callee); all behave as
   the call. No memory twin pins that a peeled call keeps the callee's effects. Invariant 2 met at its minimum.
4. Note: no `#define` note on a peeled call's rows (invariant 7 holds: the invocation; multi-line: its first line).
5. Note: thin corpus (about 80 macro-defining tests, none with a void statement call from a macro); neutrality rests
   on code reading, confirmed.
6. Note: internal/encoding.md ("Positions.", ~L1761) has no line for the peel or the item-11 skip.
7. Note: only eok_call is peeled (a void member call through a macro shows the old two errors when M7 lands).

## Reproduced
The four tests in both modes (as expected; base gives the old errors); the IL claim (no wrapper node); still-refused
shapes identical to base; 18 peeled shapes erroring at the invocation lines; macro vs hand-expanded Viper
byte-identical (708, 653, 164, 110 lines); sequencing identical; item 11 pins identical to base; 24 macro-defining
corpus tests in both modes identical output, 8 .vpr/.map identical; edg-backend's artifacts as reported; format 115
conform. Not run: run_tests.py, the whole regeneration and rejections.py (outputs diffed only), self-test, lint,
mutants.
