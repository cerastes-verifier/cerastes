**The corpus mutation run (record 0067 item 20; questions 2212, 2346 to 2348).** Each check row of the kept Viper of every must-fail C/C++ test
outside `tests/long` (6,249 tests, base `6a648313a2`) is dropped or weakened, one at a time, and Silicon is run again. A test notices a mutant
when an expected error is lost or the program verifies. Phase 1 is complete: 95,825 mutants, 300 without a verdict (162 the tool cannot place,
138 at the time limit).
A unit is (origin line of the encoder, mutant class, error category, message); 1,754 units, 29 of them origins that no mutant reaches.

**Open: 1,157 units** (1,071 whose dropped or weakened check no test notices, 57 whose strengthened form is noticed by none and which no dropped
or weakened kill explains, 29 without a mutant). Nothing is explained here; most are `permission` checks. The list is
`internal/pending/m4.8/mutation/`; writing the tests or the reasons is the row S22, beside M5 (the owner, 2348). No program is known to verify
wrongly because of an open unit: the list says what a test would not catch if the encoder lost a check.

**Not tested by the run:** `tests/long` (33 tests, 5,908 mutants); 12 tests that have no mutant (mostly termination); the mutants that only make
a check stronger (phase 2: they cover nothing); an overflow check that is off by one, a guard inside an assumed clause, a copy of a loop
invariant, a term of the leak check, an arm of a read chain (no mutant class).
