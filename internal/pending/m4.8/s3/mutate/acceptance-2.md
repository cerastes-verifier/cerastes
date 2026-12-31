**`mutate.py` over the doc examples and the mask positives (questions 10, 49; 2349), once, on the joined tree** (clang4, build 442d031b66,
before the message commit). Doc: 335 tests, 11,504 mutants: 6,905 killed, 372 equivalent or safe-direction, 2,639 unexplained survivors,
1,463 stillborn, 62 tool failures, 63 not measured (Silicon killed). Mask: 25 tests, 1,281 mutants: 1,076 killed, 76 explained, 71
unexplained, 27 stillborn, 17 tool failures (time limit), 14 `undecided` (all mask constants; their quiet re-run is owed).

**No survivor was found to be a wrong program.** 1,487 of the 2,710 unexplained survivors were run as programs with gcc 16's run contracts,
ASan, UBSan, clang's MSan and integer checks, and the loop invariants asserted: 1,099 from a `main`, 388 from a written driver over boundary
values (integer parameters only). The only stops were two `abort()` calls that the contracts allow and four time or memory limits where a
bound was dropped. 1,223 were not run; of them 30 statements drawn at random (seed 20261231) and the annotations that could have become
stronger or weaker in a dangerous way were read: none wrong. Limits: clauses with `cerastes_old`, sequences and ownership are not evaluated
at run time; 73 changed pure or predicate bodies were not run as such. The survivors are not sorted into reasons: that is left to S22.

Tool failures are all exit 3, none a verdict. Not listed before M4.8's close: "the exemption of a list instance over a leaf was never read
at a return" (a `return` deleted from a function over an owning list; also on the base), "if.failed ... the position map does not explain"
(5 mutants; the one tried is also on the base), a "cerastes bug" at a loop invariant (1 mutant; new with the rows), and Silicon's warning
under a wrong getter (36 mutants, the proper errors printed beside it; also on the base). `internal/pending/m4.8/s3/mutate/`.
