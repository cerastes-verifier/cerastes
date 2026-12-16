# edg-backend report 4: Commit R's encode.cpp lines done and proved (22 lines reworded, string-only; every proof step passes)

Outcome [R]: `src/backend/encode.cpp` has 22 lines reworded (22 insertions, 22 deletions, 40707 lines before and after, no logic touched); `scripts/format.sh --check` exits 0; the frozen R binaries (`build/m4.6/s1/frozen/r/bin/`, built from this tree, `cerastes` sha256 200a014c...) give an identical rejections record, a Viper tree byte-identical to the base, an unchanged VIR self-test, and a rej-out diff of exactly the reworded message texts (24 files, 40 lines). Nothing else in the tree was edited by me. Diff: `build/m4.6/s1/commit-r/encode-R.diff`; pre-R copy `build/m4.6/s1/edg-backend/encode.cpp.pre-R`; edit script `build/m4.6/s1/edg-backend/reword.py` (asserts one match per line).

## 1. The rewordings (line numbers as at b646f329; all `src/backend/encode.cpp`)

| Line | Subject | Now |
|---|---|---|
| 603 (comment), 31224 (comment) | a `const` struct by value / local | "waits for S15" |
| 630, 757, 31229, 39191 | `const` struct by value / global / local, `const` member (messages) | "const objects: S15" |
| 658 (comment), 737 (comment) | qualified row parameter; `const` struct global | "(S15)" |
| 14019 (comment) | sizeof operand forms staying refused | "a string literal (S15) and a compound literal (M8)" (table: `sizeof("abc")` S15, compound literal M8) |
| 15138 | address constant of kind abk_constant/abk_temporary | "the address of a string literal (M4.6) or of a constant (S15)" |
| 15166, 24746 | address of a `const` object | "const objects as cells: S15" |
| 16947 | `static const`/`static constexpr` local | "(a `const` array: M4.6; other `const` objects: S15, decision 0041 item 2)" |
| 23918, 24111 | `const` array compound literal, its address | "const objects: S15" |
| 23963 | array compound literal from a string literal | "(M8, decision 0063 item 12)" (the deviation, not in the plan's §1) |
| 24044 | array compound literal used as anything but its decay | "M8 and M4.6" became "M8" (the text names no `const`) |
| 24516 | element of an array of structures, `const` array | "a `const` array, S15" |
| 28253, 28464 | allocation converted to / `free` of a pointer to `const` | "`const` objects: S15" at 28253; "`const` objects are in S15" at 28464 |
| 39317 (comment) | `const` array member rule | "names S15" |
| 39323 | `const` array member | "const objects belong to S15" |

Two wordings differ from the table's "(`const` objects: S15)" only because clang-format 23.1.3 joins a call onto one line when the string gets shorter (a changed line count); 28464 and 39323 got longer phrases ("are in S15", "belong to S15") so the layout and the line count stay. [R: first attempt failed `format.sh --check`, the diff was exactly those two joins.]

Kept M4.6 (as the briefing listed): 188, 814, 1215, 1216, 1229, 1801, 2434, 2435, 3698, 16674, 16754, 16854, 28124. 13 + 2 (15138 and 16947 keep a partial M4.6) = 15 lines remain with "M4.6" in encode.cpp. [R: `grep -n 'M4\.6' src/backend/encode.cpp`]

Open points for the orchestrator:
1. **15138's "(S15)" for "a constant"**: the site refuses `abk_constant` (a string; P93 verified `const char *g = "glob";` prints the new text, probe `edg-backend/probe/a.c`) and `abk_temporary` ("a temporary initialized to a constant", il_def.h:3687). I put S15 on the non-literal part as the briefing proposed, but I did not find a program that reaches `abk_temporary` there: the one I tried (`const int &r = 5;` at file scope in C++) is refused earlier (`unsupported_type` "const int &"). So the "(S15)" half of that text is unverified [I]; if abk_temporary is only references, its home is M4.7/M8 rather than S15.
2. Reworded messages that no rejection test exercises (so the rej-out diff cannot show them): 15138 (I ran it by hand: prints "the address of a string literal (M4.6) or of a constant (S15)"), 23963 (by hand: "an array compound literal initialized from a string literal (M8, decision 0063 item 12)"), 24044 and 28253 (not run). Pure strings; the Viper does not contain them.
3. Texts outside my files that still name M4.6 and the orchestrator/test-mutator should confirm (see §3): `tests/memory/negative/own_payload_reject_string.c:5` ("Pre-registered from record 0073 "Not built" (M4.6)": a string payload, whose home is now M8; a historical note in a test comment, not an expectation).

## 2. The proof, with the frozen R binaries (all from the worktree, `. build/env.sh`)

| Step | Command | Exit | Result |
|---|---|---|---|
| build | `flock build/m4.6/build.lock cmake --build build/cmake -j 8` | 0 | encode.cpp, libcerastes_backend, cerastes-fe, cerastes relinked (log `edg-backend/buildR.log`); cerastes-vir-selftest not relinked (does not link the encoder; same file as the base's by name, copied) |
| freeze | copies + `frozen/r/bin/cerastes-fe.sh` (the base wrapper with its exec pointed at `frozen/r/bin/cerastes-fe`) | 0 | `build/m4.6/s1/frozen/r/bin/` |
| rejections | `python3 scripts/rejections.py build/m4.6/s1/commit-r/rejections.txt --base build/m4.6/s1/base/rejections.txt --bin-dir build/m4.6/s1/frozen/r/bin -j 8` | 0 | 3937 runs, 6048 lines, "identical to build/m4.6/s1/base/rejections.txt" (35 s; log `commit-r/rejections.log`) |
| rej-out | `python3 internal/pending/m4.5f5/s4/tools/rejtexts.py build/m4.6/s1/commit-r/rej-out build/m4.6/s1/frozen/r/bin -j 6` | 0 | 3937 runs, all exit 2; diffed with `edg-backend/rejdiff.py` (ignores line 1 of each file, the command, which names the binary directory and so differs in all 3937): 24 files differ, every differing line is a reworded message (below); listing with old and new text in `commit-r/rej-diff.txt` |
| Viper | `python3 scripts/regen_vpr.py --out build/m4.6/s1/commit-r/vpr --cerastes build/m4.6/s1/frozen/r/bin/cerastes -j 8` then `python3 scripts/vprdiff.py build/m4.6/s1/base/vpr build/m4.6/s1/commit-r/vpr` | 0, 0 | expected 10738, written 10738, missing 0; "compared 10738 entries: 10738 identical, 0 differences" |
| VIR self-test | `build/m4.6/s1/frozen/r/bin/cerastes-vir-selftest build/m4.6/s1/commit-r/selftest` | 0 | "4441 lowering cases written, 1162 rejection cases checked, 0 problems" (same as base); `diff -rq base/selftest commit-r/selftest`: 0 differences |
| format | `scripts/format.sh --check` | 0 | 126 files conform |

rej-out differing messages (40 lines in 24 files; old -> new; tags and C lines are unchanged, shown by the identical rejections record): 
- `free` of a pointer to `const` (2 lines): "`const` objects are M4.6" -> "`const` objects are in S15";
- `const` array member (2): "const objects come with M4.6" -> "const objects belong to S15"; `const` member (2) and `const` struct local (2): "come with M4.6" -> ": S15";
- `const`-qualified array compound literal (1) and the address of one (1): -> "const objects: S15";
- `static const` or `static constexpr` local (4): "(const objects as cells come with M4.6 ...)" -> "(a `const` array: M4.6; other `const` objects: S15 ...)";
- element of an array of structures not accepted (20): "a `const` array, M4.6" -> "a `const` array, S15";
- the address of a `const` object (2): "as cells come with M4.6" -> "as cells: S15";
- the type "S (a `const` struct by value ...)" (2) and "(a `const` struct global ...)" (2, with the `struct S` spellings): -> "const objects: S15".
(Counts per line group are from `grep '^  OLD' commit-r/rej-diff.txt | sort | uniq -c`.)

## 3. Final grep `grep -rn 'M4\.6' src/ scripts/ doc/ include/ tests/` (no line of an `expect:` header carries it; 31 files; none in doc/ or include/)

Forms this row builds [R unless marked]:
- `src/backend/encode.cpp` (15 lines): 188, 1801, 2434, 2435 a string literal as an array used as a pointer (items 8, 10); 3698, 16674, 16754, 16854 an array initialized from a string literal (item 2); 814, 1215, 1216, 1229 a `const` array (item 11); 15138 the literal half; 16947 the `const` array half; 28124 a counted block of characters (item 16).
- `src/vir/check.cpp:1270` (`main(argc, argv)`), `:3703` (a character element: Part H); `src/viper/selftest_cases46.inc:125` (character element: Part H); `scripts/vlibc_contracts.py:23`, `:663` (vlibc verified implementations: Part V); `scripts/test_lint_viper.py:21037` (character type: Part H).
- Tests: `tests/annotations/seq_char.c:4`, `seq_range_to_seq.c:4` (M4.6's consumer of sequences); `tests/viper-smoke/memory/s60_*.vpr` (15 files, line 125 or 126: "the M4.6 consumer" of `seq_of_range`); `tests/memory/negative/reject_string_literal_pointer.c:4`, `array_reject_string_array.c:4` (a string literal / string array, lifted by this row); `array_reject_const_array.c:4`, `global_array_reject_qualifiers.c:7` (`const` arrays, item 11); `reject_malloc_count_char.c:4`, `heap_array_unsigned_char.c:4`, `heap_array_signed_char.c:4` (counted blocks of characters, item 16); `tests/annotations/pp_raw_string_harmless.cpp:4` (a raw string object in code, a string literal).
- Needs a look: `tests/memory/negative/own_payload_reject_string.c:4` and `:5` (the line 5 note is the one in open point 3; line 4 should be checked by its owner for the table's "a string payload: M8").

## 4. State

No process of mine is running (checked `ps` for run_tests/viper_mutate/lint_viper/rejections/regen and `pgrep java`). Scratch added: `build/m4.6/s1/commit-r/` (rejections, rej-out, vpr, selftest, logs), `build/m4.6/s1/frozen/r/`, `build/m4.6/s1/edg-backend/{buildR.log,reword.py,rejdiff.py,encode.cpp.pre-R,probe/}`. `build/m4.6/s1/p93/` kept. Not committed. Stopping; Part A's briefing next.
