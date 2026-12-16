# test-mutator, M4.6 session 1: Step 0 (the Flips' lists, the names grep, Part A's tests pre-registered), Commit R's test lines

Read first: `build/m4.6/s1/briefings/common.md` (rules for every agent), then the plan
`.claude/plans/m4-6-chars-and-strings.md` §1 (scope, "Not built", **the Flips F1 to F5**), §2 (record 0075's rule
text: items 1 and 2 closely, items 3 to 17 for what later parts build), §3 (Part A's test list and proofs), §8;
`tests/README.md` (the `expect:` grammar and categories); `internal/notes/m4.6.md` (the sites and pins the planning
found: "What the planning read").

**Your files:** `tests/` (viper-smoke included), the doc examples under `doc/modules/ROOT/examples/`, the harness
(`scripts/run_tests.py`, `scripts/test_run_tests.py`) and its tables, `scripts/viper_mutate.py`; scratch under
`build/m4.6/s1/test-mutator/`. **Machine share: 5 verifier runs.** Role name for report and state files:
`test-mutator`.

## 1. The Flips' lists, computed by rule (now; read-only)

For each Flip, write the rule you used (a grep, a script, a query over a regeneration) and the list it gives, and
compare it with the plan's list. **A file the rule finds that the plan's list does not name is a STOP** (report it at
once; change nothing).
- **F1** (Commit R): every test file that names M4.6 (`grep -rln 'M4\.6' tests/`: 46 files at `b646f329`), each
  line classified by `build/m4.6/s1/briefings/commit-r-homes.md` (keeps M4.6, or its new home S15/M8), and
  `doc/modules/ROOT/examples/` the same.
- **F2** (Part A): `array_reject_string_array.c` and the global and `static` twins of its rule (an array initialized
  from a string literal: every pin whose `expect:` line is the refusal "an array initialized from a string literal",
  in each storage and both modes).
- **F3** (Part C): `reject_string_literal_pointer.c`; the pins of a `const` array that is local, global or a `static`
  local (`array_reject_const_array.c`, the `const` line of `global_array_reject_qualifiers.c`, the array case of the
  `static const` pins). And the pins that **keep** their lines: `reject_string_constant.c` (`(long)"abc"`),
  `reject_sizeof_string.c`, the row-parameter pins (ruling 352), the `const` structure/member/compound-literal pins
  (S15).
- **F4** (Part H): `reject_malloc_count_char.c`, `heap_array_signed_char.c`, `heap_array_unsigned_char.c`, the
  character cases of the bare `malloc(n)` and `calloc(n, 1)` pins, the self-test case `h1a_check_char_element`
  (`src/viper/selftest_cases*.inc`); `own_payload_reject_string.c` keeps its `expect:` line.
- **F5** (Part M): none pinned (the planning found no test that uses `argc` or `argv`): confirm by rule (a `main`
  with parameters in any test, both modes).
- **The names grep:** no test defines or declares one of the twelve names (`strlen`, `memcpy`, `memcmp`, `strcmp`,
  `strcpy`, `memset` and their `vlibc_` twins) or any `__vlibc_` name; list every test that includes `<string.h>` or
  `<cstring>` (the planning found only `tests/edg-smoke/libcxx_headers*.c*`) and every test that calls one of the
  six (it would change verdict once vlibc's header gives them contracts: today `call_without_contract`).
Report as `test-mutator-report-1.md`.

## 2. Part A's tests, pre-registered (now; a list, not files)

About 50 files `tests/memory/char_*.c` (must-verify) with twins and pins in `tests/memory/negative/` (follow the
directory conventions you find). For each: the file name, what it shows, the record item it tests, its `expect:`
line(s) (a must-fail names one error at one line for one cause; a pin names its tag and line), and its modes. The
plan's §3 list: **each accepted form of item 1 for the three types** (`char`, `signed char`, `unsigned char`) with a
twin failing at its row: a local, global, `static` and member array; `owns_range` and `reads_range` over a character
pointer; `p + i` and `p[i]`; a loop that reads and one that writes; `cerastes_forall` over two character ranges; a
`pure` function from a character range to a sequence (`cerastes_seq(char)`, record 0074); **`size_t` counts** in a
range, a quantifier and a measure, with twins (a count that overflows; an index past the count); **item 2** (`char
s[] = "abc";`, `char s[N] = "abc";`) in each storage (local, global, `static` local) for the three types, the fit
cases (exact fit with the terminator, shorter: zeros after, longer in C: no terminator), a twin reading past the
terminator or the array, a twin that checks a wrong byte; plain `char`'s values read as signed (a twin that assumes
`'\xff' == 255`); **one pin per form of §1 this part owns** (a plain `char` index: `char_subscripts`; a wide or UTF
literal initializer: M8). Both C23 and C++20 modes as the harness runs them (`char s[3] = "abc"` is ill-formed in
C++: C only). Write the list to `build/m4.6/s1/test-mutator/part-a-tests.md` and report it as part of report 1.
**The files are written after the orchestrator files record 0075** and run, once each, on the build the
orchestrator names (Part A's).

## 3. Commit R, your lines (after the orchestrator says the baseline is in)

`build/m4.6/s1/briefings/commit-r-homes.md`: the table and the rules (no line added or removed, no `expect:` line
touched). Yours: the test comment lines and any `doc/modules/ROOT/examples/` lines that name M4.6 for a form this row
does not build. Report the diff (`git diff --stat` and the lines) as `test-mutator-report-2.md` when done.

## 4. S61's fixtures (when the second il-analyst reports them)

`build/m4.6/s1/s61/` will hold `.vpr` fixtures with header comments; you commit them as
`tests/viper-smoke/memory/s61_*.vpr` with their twins, in the viper-smoke format (see the existing files there, e.g.
`s51_*`), and run them once through `run_tests.py` when the orchestrator gives you the runner.
