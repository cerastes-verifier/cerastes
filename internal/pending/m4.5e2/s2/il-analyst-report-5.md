# il-analyst report 5 (instance 4): Task 4, format of src/viper/selftest_cases42.inc

**Done. Snapshot refs/tmp/e2-il27 = a4d7dd7bcba305496ad6b02b10e5d5dcdab9a904, parent refs/tmp/e2-il26, one path: src/viper/selftest_cases42.inc (+5 -4).**

(1) Format. Ran `"$CERASTES_CLANG_FORMAT" -i --style=file src/viper/selftest_cases42.inc` (the pinned 23.1.3 from build/env.sh; that one file only; lower.cpp and encode.cpp untouched, `git diff --quiet refs/tmp/e2-il25 -- src/vir/lower.cpp` still holds). Before/after copies: build/m4.5e2/il/cases42.before and cases42.after. The diff (`git diff --no-index`) is three hunks: the description string of `lc("e2x_pass_parameter_ok", ...` and of `lc("e2x_return_cond_past_range_fail", ...` moved to their own line, and `f->body = k.blkc({k.decl(v, nullptr),` joined with the following `k.es(...)` line onto one line. Layout only, checked by a token-stream comparison (python: string literals and `//` comments verbatim, identifiers/numbers, single other characters; whitespace and line breaks dropped): 2404 tokens before, 2404 after, equal (True). (`git diff -w` alone would still show the joined line, so the token comparison is the check.)
(2) Ran the compile here: `flock build/m4.5e2/build.lock cmake --build build/cmake` rc=0.
(3) Ran: snapshot e2-il27 path-limited, shipped to lane il, `build --fast` 47 s; lane `git status --short` empty, HEAD a4d7dd7b. Self-test: "3738 lowering cases written to build/e2il/x5, 641 rejection cases checked, 0 problems". `diff -rq build/e2il/x4 build/e2il/x5`: no output, IDENTICAL, 7476 files each (x5 removed afterwards; x4 = e2-il26's output kept).
(4) Ran in the lane, on that tree, with the file tracked (`git ls-files src/viper/selftest_cases42.inc` lists it): `scripts/format.sh --check`: **"99 files conform"**, exit 0. Here: `git diff --quiet refs/tmp/e2-il26 refs/tmp/e2-il27 -- src/vir/lower.cpp src/viper/selftest.cpp` holds (ran: others-same).

Snapshot row: | refs/tmp/e2-il27 | parent e2-il26; src/viper/selftest_cases42.inc only (+5 -4) | layout by the pinned clang-format | compile ok; format.sh --check in lane: 99 files conform | 3738 / 641 / 0 problems | byte-identical to e2-il26's x4 | n/a |

State file updated (names e2-il20 to il27). Lane il clean at e2-il27. Token count: not known.
