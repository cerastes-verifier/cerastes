# q1020-impl report 2: differential and the two follow-ups (19:41 UTC)

## Outcome
**NEEDS A DECISION: the pin commit changes 5 existing tests (8 runs); they FAIL now.** Everything else is identical. I changed no expect line.

[R] `tests/scalar/negative/source_integer_{above_u64_in_if.c, above_u64_through_macro.c, from_2_63_in_if.c, wb_from_2_63_in_if.c,
z_from_2_63_in_if.cpp}` expect `cerastes-ambiguous_source_text` (0011 item 4 (d)); they now get `pp_value_wraps` (#3634) first, from
the front end. Still refused (exit 2). Lines the same except through_macro: L8 (the `#define`) -> L9 (the `#if`). `uz` and
`in_unreached_macro` are unchanged. run_tests: 8 failed, 0 passed.
[I] All come from the fork commit's LITERAL check (`expr.c`, "a literal that does not fit its type": the caret is under the literal).
Options: (a) drop that hunk from the fork commit: the five stay as they are, and 0011 (d) already refuses such literals in the
program's conditions, lists and `-D`s (no change against `main`; I have not built this); (b) the owner lets the five expect lines
become `rejected pp_value_wraps` (through_macro @ L9). I would take (a), if the fork's audit sees nothing only the hunk catches.

## Differential ([R], build with the pin 4af5462523, `main`'s build and tree as the base)
- Viper: 26,244 old files (13,122 .vpr + maps) identical; 3,777 of them only after mapping the worktree's name in paths; 0 different,
  0 missing. 44 extra files are the new tests. `tests/long/`: 152 files identical.
- Rejections, whole output: 5,079 of 5,087 runs in rejections.py's set identical (the 8 above); the 82 rejected runs outside it
  (doc examples, tests/long, other directories): all identical.
- 150 C and C++ standard headers, one program each: identical exit and output; none wraps in an `#if`.
- `check_edg_options.sh` (386 options), `check_edg_config.sh`, `check_vlibc_headers.sh`, `check_paths.py`: pass. Nothing else I
  found reads the pin; check.sh's "token table" is the Viper token list, and the Viper did not change.

## Question 1021 in the driver
- `--diag_error=pp_value_wraps` (C and C++), by tag: the option takes tags, an unknown tag is a command-line error. Shown as
  `"file", line N: error #3634: integer wraparound, overflow or out-of-range value in a preprocessing expression` at the condition.
- [R] mul.c, shift.c, shift.cpp, true.cpp refused (true.cpp also prints `main`'s own #61). A `-DX=0u-1` read by `#if X`: refused.
  A system header's `#if 0u - 1 > 0`: a hard error at the header's line.

## Follow-ups
- Unread-file line: fixed, and exact from the markers: on leaving a header EDG names the includer at the directive's line + 1
  (lexical.c 8594-8602). A directive continued over lines is reported at its last line. Self-test case added.
- [R] after the last build: `--selftest` 1001 checks, `format.sh --check` 146 files, the new tests with the prover
  `run_tests.py -j 4`: 232 passed, 0 failed (both doc examples of 1020 and the 1021 one among them).
- Time per run (report 1, before the pin): C 64 -> 64 ms; C++ with libc++ 3475 -> 3555 ms.

## State
Nothing committed; nothing of mine running. `third_party/edg` is detached at 4af5462523 (yours to stage). Not run: check.sh, the
whole suite with the prover, build_docs. Evidence: `q1020/diff/` (base, new, long-*, raw_rej.{py,log}, rest.py, cmp.py; large,
delete when done).
