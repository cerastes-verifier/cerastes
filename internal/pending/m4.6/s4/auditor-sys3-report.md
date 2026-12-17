# Soundness re-read SYS3: the fix of SYS2's S1 (the primary file's continuation)

**Verdict: PASS (0 blocking).** Three should-fix items (a test gap, a position, stale evidence files), four notes.
Started 17:10Z, closed 17:21Z (inside the 20 minutes). Binary: `build/cerastes`, cmp-equal to
`build/m4.6/s4/frozen/sys2/cerastes` [R]. Every probe went through `--cerastes_verify_selftest=silicon_timeout`, one
run at a time; no Silicon proof ran. Probes and outputs: `build/m4.6/s4/auditor-sys3/p/` (`out/` holds the outputs and
three IL dumps). [R] = read in code or in output I produced; [I] = inferred.

## Blocking
None. In 22 probes no program file read with the front end's system relaxations reached the encoder, no program text
was admitted into an exempt class, no wrong program verified. Every shape with a continuation was refused, exit 2.

## The three questions

**1. Is the continuation identified positively, and is every other top-level record an internal error? Yes.**
- `clone_current_input_file` (`third_party/edg/src/lexical.c:8369-8427`) does `*new_file = *old_file` and links
  `old_file->next = new_file`; its only caller with a null file is `record_resumption_of_source_file`
  (`il.c:4213-4234`), called from `preproc.c:2549` and `2576`, both under `cpp_output_form` [R].
- IL of `q9.c`, `q8.c`, `q5.c` (`out/*.il`): the clone has `top_level_file: TRUE` and its `full_name` is the same text
  object as the primary's (same address in the dump); a second linemarker clones the clone, so the chain is
  primary -> C1 -> C2, which the loop at `src/backend/system_read.cpp:95-105` follows [R].
- Any sibling whose `full_name` is not that pointer, a null primary name, or a repeat is `internal_inconsistency`
  (`system_read.cpp:97-103`) [R by reading; no program can make one, so not exercised].
- No other mechanism links a top-level record with the primary's name: `record_start_of_source_file` with a null
  parent (`il.c:4016-4029`) needs a push at stack depth 0 that is not an implicit include (`lexical.c:8208-8219`),
  which the driver's command line does not produce [R code; I for "never"].

**2. Are the continuation's children walked as the primary's, and can anything now pass unrefused and reach the
encoder? Walked as the primary's; nothing found that reaches the encoder.**

| probe | shape | result (all exit 2, no `.vpr`) |
|---|---|---|
| `q1.c`, `q1.cpp` | pair (flag `2`), route include on the next line | `program_file_read_as_system` @ 4 |
| `q2.c` | pair, route include on the continuation's third line | @ 6 (its own line) |
| `q3.c`, `q3.cpp` | pair closed `2 3`, route include | @ 5 |
| `q4.c` | pair closed `2 3`, then `#include "h_ex.h"` (quoted, excess initializer) | `program_file_read_as_system` @ 5 |
| `q13.c` | `2 3`, `<stddef.h>`, then route include | @ 6 |
| `q5.c` | two pairs in a row (two continuations), route include after the second | @ 9 |
| `q6.c` | nested pairs, route include | @ 7 |
| `q9b.c` | pair, then `# 7 "<primary>" 3` (second clone, flagged), route include | refused, line shown 8, physical line 6 (S2) |
| `q7c.c` | resumption names another file (`# 4 "other.c" 2`), route include | refused, shown at `"other.c", line 5` (no clone is made) |
| `q7.c` | same with an excess initializer, no flag 3 | EDG error #1162 |
| `q7b.c` | `# 4 "other.c" 2 3`, excess initializer | `line_directive_in_verify` @ 1 and @ 3 |
| `q10.c`, `q12.c` | `2 3`, excess initializer, no include | `line_directive_in_verify` @ 1 |
| `q8.c` | pair, then `# 9 "evil.h" 2 1 3`, excess initializer | `line_directive_in_verify` @ 1 |
| `q9.c` | pair, then `# 7 "<primary>" 3`, excess initializer | `line_directive_in_verify` @ 1 |
| `q11.c` | lone `# 4 "<primary>" 2`, route include | `program_file_read_as_system` @ 5 |
| `q14.c` | two plain `#line`s, route include | refused, line shown 10, physical 5 |
| `q15.c` | pair resumed as `# 100 "<primary>" 2`, route include | refused, line shown 101, physical 5 |

- The reliance on `line_directive_in_verify` holds for every shape with a continuation. A top-level clone needs a
  cloned stack entry popped back to the primary; that entry was pushed together with a record that has no file name
  (`preproc.c:2599-2616`), whose lookup entry starts on the line after the opening linemarker. The closing linemarker is
  on a later line, so the entry is not reused (`il.c:3858-3869`), and its physical file is the primary, never a system
  file. `reject_line_directives_pass` (`encode.cpp:42935-42976`) therefore reports it [I from code; R for the probes].
- `q8.c` shows why this matters: its second linemarker sets `from_system_include_dir` on the clone
  (`preproc.c:2584-2590`) and leaves no record of its own; the IL has only the pair's `foo.h` record. The refusal rests
  on the opening record alone, and it is there.
- A file included below a flagged continuation is itself flagged (`lexical.c:8159-8162`) and refused by this pass
  (`q4.c`).

**The builder's choice (anchor = the primary, not the clone): correct, and it cannot hide a refusal.**
- All three paths of `report_file` report (`system_read.cpp:44-65`); the anchor only picks the position.
- The fact behind it holds: at end of input EDG sets the primary's `last_seq_number` to the file's last
  (`lexical.c:8475`; `q5.c` IL: primary 1..11, second continuation 8..11), so `find_file_for_seq` (`il.c:4300-4325`)
  always starts at the primary and never returns a clone. `q2.c` and `q5.c` get their own lines.

**3. The builder's proofs, spot-checked.**
- Reproduced: the source trees (frozen/sys -> frozen/sys2 differ in `backend/system_read.cpp` only, 29 added and 11
  removed; every file of the working `src/` hashes to the sys2 tree `85dfcabd`).
- Reproduced: `lm1.c`, `lm1cpp.cpp`, `lm2.c` `line_directive_in_verify` @ 1, exit 2; `lmr1.c` @ 4, `lmr2.c` @ 4,
  `lmr3.c` @ 5.
- Reproduced: the two pinned tests in c23 and c++20 (`sysroute_linemarker_pair.c` @ 8, `sysroute_linemarker_route.c`
  @ 12, each its own `expect:`).
- Reproduced: regeneration of `tests/scalar/abs_value.c` and `tests/scalar/sysroute_twice_quoted.c` (c23): Viper and map
  byte-equal to `port3/vpr`; `abs_value` also equal to `base/vpr`.
- Not re-run: the two self-tests, format, object identity, the full regeneration and `vprdiff`, both rejections diffs,
  `lm4`/`lm5`/`lm7` and the nine "byte-identical" outputs.

## Should fix

**S1. The flagged continuation and the chain have no test.** `tests/scalar/negative/sysroute_linemarker_pair.c` and
`sysroute_linemarker_route.c` both use flag `2` and one pair; no file under `tests/` or the doc examples has a
linemarker pair closed with `2 3` (grep) [R].
- Unpinned: the reliance itself (`lm2.c`/`q10.c`: `2 3`, then a construct the relaxations admit, must be
  `line_directive_in_verify`). This is the only thing between a system-read continuation and the encoder.
- Unpinned: `!parent.continuation` at `system_read.cpp:120` (`q3.c`, `q4.c`) and the `c = c->next` chain at line 95
  (`q5.c`, `q9.c`). A mutant of either would survive the suite [I: `mutate.py` not run].
- The probe files are ready must-fail tests.

**S2. The line shown is the presumed line, not the physical one (invariant 7).**
- `q15.c`: `line 101` in a 6-line file. `q9b.c`: 8 for 6. `q14.c`: 10 for 5. `q7c.c`: `"other.c", line 5`.
  `lmr3.c`: 5 for 6. All still refused.
- `q15.c` and `q9b.c` are new with this fix (before it: an internal error with no position). `q14.c` and `q7c.c` have
  no continuation, so they should behave the same on frozen/sys [I: not run there].
- For `lmr3.c` the builder's cause ("a `#line` in between shifts") is imprecise. More likely EDG's end-of-source rule
  runs over every top-level record (`il.c:4397-4405`), so the line after an ended continuation maps one back [I]. Its
  "cosmetic" stands.
- Repair: report at the physical line, as `reject_line_directives_pass` does, or report the linemarker too when the
  primary has a continuation.

**S3. The builder's saved outputs for its own probes are stale.** `build/m4.6/s4/port3/p/lmr{1,2,3,4}.sys2.out` are
dated 17:00:20Z, before the frozen binary (17:01:46Z), and `lmr1.sys2.out` shows no position: they are the replaced
first cut's. The report's table (`@ 4`, `@ 4`, `@ 5`) is right on the current binary (re-run, above); the files on disk
contradict it and should be regenerated or removed.

## Notes
- N1. "or a `#line` directive" is wrong in `system_read.cpp:86`, `internal/encoding.md:2620` and report 3: a standard
  `#line` never clones (both calls are under `cpp_output_form`; `q14.c` has one top-level record) [R]. The other maker
  is a later linemarker that repositions inside the continuation (`q9.c`). Decision 0011 lines 129-134 say "linemarker
  pair": correct. The draft `build/m4.6/s4/drafts/0011-item4-628.md:23` still says "a second top-level record".
- N2. Not from this fix (same on frozen/v2d and frozen/sys): a linemarker on the last line of a quoted program header
  is not refused. `q16b.c` reaches Silicon (exit 3, the hook) on all three binaries [R].
  - No line follows it, and the flag does not leak: in `q16.c` the primary's excess initializer right after the include
    is still EDG error #1162 [R]. No soundness effect found.
  - Cause [I]: the record's lookup entry is reused when the includer resumes (`il.c:3858-3869`), and the pass walks
    lookup entries, not records.
  - Decision 0011 item 4 says such a directive is not allowed. To settle: walk the source-file records instead, or
    record that a directive with no line after it is let through.
- N3. Below a continuation, `physical_file` gives the primary's record for the included file's lines too (the same
  fact as the anchor's). A system header included after a pair would count as the primary's text: more checks, never
  fewer [I]. It only reaches `check_annotations`, whose errors also end the run; the encoder never sees such a file.
- N4. SYS2's S2 (no position past a pair inside a quoted header) and its N1 (`primary == nullptr` returns false) are
  unchanged, as the builder says; not re-probed.

## Not read, not run
- `internal/encoding.md` beyond line 2620, decision 0011 beyond lines 122-137, the doc pages, the tests beyond the two
  pins' heads, `scripts/`.
- No Silicon proof, `run_tests.py`, `check.sh`, `mutate.py`, macOS, or `/usr/local/include`.
- Not probed: the primary including itself around a pair, the `%:` spelling on the continuation path, `-I` variants,
  a system header's annotations below a continuation (N3).
- `--dump_configuration` not run: whether implicit inclusion is compiled in is not determined; the IL facts above do
  not depend on it.
- Processes: none of mine left. The `test_run_tests.py` on the machine is not mine and was not touched.
