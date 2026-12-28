# edg-backend-B, instance 2: report

Outcome: the three refusals and Audit W1 findings 1, 3 and 5 stand in W; src/ is final. Nothing committed, no expect: line changed by me.
format.sh --check: 183 conform. `cerastes --selftest`: 1683 checks passed (workstation binary built from the final src/).

## Flips (the owner's)
- 2151 (five tests) and 2152 (guard_skipped.cpp): answered or asked. 2153: two pinned self-tests in UserHeaderPassedByTests whose accepted twin
  is now refused (rule 1; item 10), plus one whose text alone changes (the orchestrator's). My earlier "placement artefact" was wrong for the twins.
- Re-measured on clang4 (W against W without the three rules, default and --stdlib=libc++, 25,935 runs each): the only differences are in tests new
  in this session; no existing test changes. Self-test classes that run a real tool: only 2153's differ; the classes that failed there for my
  env.sh's include path pass with it corrected.

## What a run costs more (clang4, front end and back end only, best of 3, ms: without rules -> with; "cond" needs the listing)
                    settled without listing     listing
 <stdlib.h> alone       364 -> 455               360 -> 533
 <string>              3019 -> 3360             3064 -> 3888
 <iostream>            4131 -> 4733             4128 -> 5009
 ten includes          8114 -> 8960             9354 -> 10747
The name pass is about +10-15 %, the listing about +5-10 % more. Likely gain, not tried: compute pp_macro_definitions once, not per pass.

## How it stands
- src/backend/late_checks.{h,cpp}: errors collected at the end of verify_encode, printed by the driver behind every other gate (verify_main.cpp,
  pragma_gate.cpp check_late_errors). Rule 1; rule 2; item 10; findings 1 (with item 10's pass). Finding 3 in config_macros.cpp (229 names).
  Finding 5: says_major_version (verify_config) with self-test rows; the internal error's text is unchanged.
- Item 10: of the record's three shortcuts only "outside every conditional group of an opened file" is built; the front end's listing decides the
  rest, so the record's sentence on three shortcuts is wider than the code (same outcomes; say so there or ask for the other two).
  Hook --cerastes_verify_selftest=include_evidence compares it with the listing.
- Beyond the filed words, accepted by you: push_macro/pop_macro is a read; `cerastes` outside [[ ]] anywhere.
- is_mode_query: __valid_range, __valid_range_aux, __check_singular, __can_advance. Group H's text corrected.

## Still gets through, or not covered
- 2130: under `#define _STDLIB_H`/`_STRING_H` in C, cerastes has `size_t` and the build has none; no wrong verdict found. In C++ a front-end error.
- index/rindex (finding 1's cause, older): verify, as the record says (0084 C7).
- A command-line body is refused with no position, also where the program reads the macro (no second report at the line, unlike 0011's names,
  for `cerastes` only).
- Rule 2: declarations in blocks, templates and friends are refused by older rules first; M5/M7 owe a check that this gate sees them.
- Not run: the full run_tests.py, the prover over the attack programs (front-end verdicts only, but one pair), macOS.

## Diffs (on W with the switch; build/cxx-library/s2/edg-backend-B/)
w-rule1.diff, w-rule2.diff, w-rule3.diff (item 10 with findings 1, 3, 5; cxx_library.* left out, but selftest.cpp/verify_main.cpp there may hold
edg-backend-A's finding-2 hunks). The first two mode-query names and group H's text are in no rule diff (two_readings.cpp, selftest.cpp,
config_macros.cpp). encoding.md has a section, il-inventory.md a chapter. State: ../edg-backend-B-state.md.
Counsel calls: none. Left on clang4 in cxxlib-s2: /work/proto, /work/w-new, /work/w-old (nothing running).
