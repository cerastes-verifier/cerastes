# test-mutator-A4, report 1: the recordings of the fork's tip 59dcfb6e98 that nobody had read

## Outcome
**No stop. No wrong expectation found.** Nothing in F was changed; no counsel call; nothing of mine is running.

## Item 1: `git -C F diff 789b19d6a7 a8fafbf1ee -- tests`
- [run] Only additions (6 new tests with 24 recordings, 12 `changes.log` lines); no older recording changed. The 6 tests are
  `GH-constant-origin-{generic,literal-operator,sinks,sinks-c,string-pool,string-pool-c}` (the string-pool pair was not in your list).
- [read] Every constant of configuration 1 against the source; configuration 2 by diff (header line, numbering, type names, extra template
  parameter entries; no `origin:` difference). Every `cno_literal` stands on one literal token; the two `cno_empty_initializer` are
  `d{}` in `CT`; no `cno_enumerator`. The `GH-constant-origin-string-pool*` attribute strings have no origin, the program literals do.
- Known, seen again (audit M2 N-c): in `-generic` the members 9111, 9112 of the compound literal that `__generic` picks keep `cno_literal`
  (constants #9, #10); only the container is cleared. [read] `forget_origin_of_constant_copy` (members too) is called at one site only,
  `exprutil.c` 18208. Record 0084 M5 still says "Where M4 or M5 clears a container, it clears its members too", and the test's comment
  says "nothing recorded ... or an aggregate". Not a wrong value by itself; the record's sentence is what differs.

## Item 2: the event, `git -C F show 8f77e97627 -- tests`
- [run] `ppcheck.py`: 95 distinct event lines in all `GH-pp-events*` recordings at the tip, each position checked against the source
  character (or the macro name there); 0 bad. A position equal to the operator's occurs only where the operator comes from a macro.
- [run] `strip.py`: the older recordings differ from the parent only by the inserted positions, except the one expected chain change
  (`chain`, `chain-c` line 37 `[]` -> `[STR]`, plus positions; `ms`, `preinclude` positions only, checked by eye).
- [read] `operand`, `operand-c`, `operand-ms`: every column and chain member, order included, matches the source and headers.
  `__pragma(WARNING(push))` and `disable : NUM` have an empty chain because the unrecognized pragma's tokens are not expanded.
- Gap, already audit P1's P3: no recording has ` written at ` (every `GH-pp-events*` test runs with FULLY_RESOLVED_MACRO_POSITIONS 0),
  and C5 rests on those places. Half B needs the cerastes test.

## Item 3
- `GH-enumerator-kept-expression{,-c}`: generated C++ equals the source expression for every case. `changes.log`: cp PASS, x86_64 REQUIREMENTS NOT MET.
- `GH-using-enum-attribute-registered`: an error on line 17 in all three modes.
- `GH-pp-events-attributes`: `default.1.1.txt` gains line 53 only, as expected. **`edg_x86_64_cp.1.1.txt` gains lines 51, 53 and 55**
  (your "nothing else" holds for the default recording only). [inferred] the cp configuration keeps unknown attributes, so
  `disallow_attributes` sees them; consistent with the source and the fix.
- `GH-pop-macro-restore`, `GH-pp-events-pop-macro-c`: every "declared at line" and "defined at line 14/21" is the definition the pop restores.

## Item 4: `constexpr-string`
- The briefing differs from the tree: **7** recordings (`default.1-7`), not 10, and they are **not deleted**: each loses 74 lines,
  the same in all seven: 10 "static assertion failed" with "final comparison was N == +-1" (diagnostic lines 101, 102, 112, 113, 151, 152,
  154, 155, 157, 158) and one without a note (line 173). All eleven assert `== 1` or `== -1`, so they hold with the clamped value.
- The 32-bit recordings never had those messages (the value was the host's memcmp) and are untouched.
- Line 173 (file line 177) carries clang's `expected-error` "not supported" (bool array); EDG now accepts it, as it already accepts line 176.
  [read] The x86_64 `imported.log` expects ABORT for this test (segfault at its end, older).

## Item 5: regexes on the recording's text (`mut.py`); all pass before
- generic: 9101 given an origin fails regexes 1, 2; 9124 -> 9125 fails 19.  operand event: rparen column 33 -> 32 fails it.
- kept-expression: `__extension__ B` -> `B` fails 3.  pop-macro: "declared at line 52" -> 50 fails 4.  pop-macro event: line 14 -> 16 fails it.

Scripts: `S/test-mutator-A4/{ppcheck.py,strip.py,mut.py}`.
