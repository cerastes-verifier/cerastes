# edg-backend-m4 report 1 (B1' repair of the directive classifier, two trees)

## Outcome
DONE, no STOP. The classifier now returns "no exempt line" for a file in which the readings that differ in digit separator, stray quote or lenient splice disagree on where any logical line starts or in which state. The raw-string reading is not compared (the two raw groups are each compared inside themselves). x1.c's shape is not exempt (selftest); controls stay exempt. **No file on this machine loses an exempt line** (29,932 files, old vs new classifier: identical output). Both trees built, tested, frozen. All [R] (run this session).

## Hunks
m4.6 `src/backend/macro_channel.cpp`:
- :138-149 `struct LineStart {first_phys, state, raw_close}` + operator==.
- :151-152 `read_with(..., std::vector<LineStart>& starts)` (signature).
- :253 `starts.push_back(...)` in `start_line` (state 0 code/1 block/2 line/3 raw; raw delimiter only in raw state).
- :~442-446 comment of `classify_text`; :472-474 `first_starts[2]`, `have_first[2]`, `disagree`; the loop (:~476-490) records starts per `rd.raw_strings` group and sets `disagree` if a reading's starts differ from the group's first; :493-496 `if (disagree) { exempt all false; return }`.
m4.6 `src/driver/selftest.cpp` :1306-1313 (after the "quote after a number" case): 4 checks: `mixed` = x1.c's text (with PROG for MARK5): line 5 not exempt; lines 1 and 3 not exempt; control `"#if 0\n0'1 /* c */\n#endif\n#if X\n"` line 4 exempt; control `"int a = 0'1;\n#if X\n"` line 2 exempt. (First control I wrote, with the comment left open, was wrong: it is itself ambiguous; replaced.) format.sh reflowed one line.
audit-cm: `src/backend/macro_channel.cpp` = m4.6's with lines 42-50 (the two V2 functions) kept as cm's `return false` form; `src/driver/selftest.cpp` the same 4 checks at the same anchor.
`diff` of the trees: macro_channel.cpp differs only at :42, :44, :47, :49 (the V2 block); the `test_directive_classifier` function is byte-identical in both selftest.cpp; the other selftest differences are V2's test_paths block.

## m4.6 tree
- Build `flock build/m4.6/build.lock cmake --build build/cmake -j 8`: rc 0, no warnings (edg-backend-m4/build1.log, build2.log after format).
- `cerastes --selftest`: 277 checks passed (273 + 4). `cerastes-vir-selftest`: 4487 lowering, 1205 rejection, 0 problems; `diff -rq` vs m2/vir-selftest identical.
- Probes (hook, `edg-backend-m3/probe.sh`): 170 files (auditor-m/p, orch-z01, auditor-m2/p *.c/*.cpp incl. x1.c, minus x1h): rc and first error identical, frozen/m2 vs new (res-old.txt / res-new.txt). **x1.c itself does not change**: it is a user file, refused/accepted by rules that do not use the classifier (the classifier is only consulted for protected files; M2 noted the same); x1's shape is covered by the selftest only. Note: the brief's "x1's shape changes to refused" cannot show end to end.
- Regeneration `regen_vpr.py --out build/m4.6/s3/m3/vpr -j 2`: 11336 expected, 11336 written, 0 missing (385 s); `vprdiff m2/vpr m3/vpr`: 11336 identical, 0 differences.
- `scripts/format.sh --check`: 130 files conform.
- Real-file scan (the "no protected file loses an exempt line" check): the M2 classifier (cls/cls2.cpp) and the new one (edg-backend-m4/cls/new.cpp = the live code) over 29,932 files: /usr/include, /usr/lib/llvm-21/include (libc++, clang), gcc 12-16 include dirs, /usr/local/include, include/, vlibc include+src, the library fixture, tests/, and the 4,500 linked files of M2: output identical, 0 differences; 8,422 files have at least one exempt line (so the comparison is not vacuous). macOS not determined.
- Frozen: `build/m4.6/s3/frozen/m3/` (README, sha256).

## Commit M's tree (audit-cm)
- Build (same flock, its own build/cmake): rc 0, no warnings; format.sh --check 128 conform.
- `cerastes --selftest`: 264 passed (260 + 4). VIR self-test 0 problems; `diff -rq` vs q3/selftest identical.
- Hook probes: z01, z05, m09, m10 rc 2 `cerastes-program_macro_in_system_file`; 8 feature tests (4 + 4 twins) rc 3 under the hook; their .vpr and .map byte-identical to edg-backend-cm/probes (no Silicon run).
- Frozen: `build/m4.6/s3/frozen/cm2/` (README, sha256).

## Notes
- Cost of the repair: a file with a backslash-blanks-newline (lenient splice) now loses all exempt lines if the splice moves any logical line start; the scan found no such file here.
- Scratch: build/m4.6/s3/edg-backend-m4/ (cls harnesses, probe outputs, logs). No processes left (checked `ps`). The c3 builder's processes seen in `ps` are not mine.
- Record text: item 4's sub-item should say the readings are per file and that the line-start states of the ambiguous readings must agree (the orchestrator's text; I did not edit the record).
