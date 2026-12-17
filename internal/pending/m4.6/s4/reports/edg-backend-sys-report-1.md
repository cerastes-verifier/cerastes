# edg-backend-sys report 1 (M4.6 session 4, design of question 628's refusal)

Outcome: the design is written in `build/m4.6/s4/part-sys-encoder.md` (waits for `build/m4.6/s4/GO-SYS`). No `src/`, `tests/`, `doc/`, `scripts/` file
touched; no EDG change needed [R]; nothing committed. Processes started (probes, survey) all finished; none left.

## Findings [R unless marked]
- The flag is `a_source_file.from_system_include_dir` (il_def.h:218). Set by `push_input_stack` (lexical.c:8159) when the including file has it OR the search
  entry is a system directory: so it is **inherited** by every file a flagged file includes, quotes or angle (probe `p4`: `w.h` included by `"w.h"` inside a
  `<../..>`-reached header is flagged). The primary file is never flagged. In a verify run nothing in cerastes compares it with the path rule
  (`seq_is_in_system_file` and `seq_in_verified_file` decide by path only).
- Reproduced on frozen/s3end with the regeneration hook: through `<../tests-path/h.h>` from `<repo>/include` the four constructs (#1162, #1828, #1422,
  #138) in C, and #1422 in C++20, reach the encoder with no diagnostic; through quotes each is the front end's error. (In C++ #1162 and #1828 are hard errors #146/#144 on both routes.)
- Library files (`<vlibc>/include/vlibc/*.h`) are flagged AND verified by path, so the exempt class is library files plus vlibc's own sources
  (<vlibc>/src), not the sources alone as the briefing says; without the library exemption every `<string.h>` program would be refused.
- Other routes with the same disagreement: `-I<system directory>` (EDG #1819 keeps the system entry; cerastes drops that directory from its system list)
  and `/usr/local/include` (passed to the front end as system; cerastes calls it a user directory). Today `-I/usr/include` or `-I<clang resource dir>` already fails the encoder on the SDK's headers; `/usr/local/include` is empty here.
- Survey: no existing test or doc example has a flagged-and-path-verified non-exempt record: 8735 sources in C23/C++20 by extension, plus the 6821 `.c`
  tests that also run in C++20 re-run in C++20: 0 records (`edg-backend-sys/survey-all.txt`, `survey-cppc.txt`; the survey flags my 3 probe files, so it sees the class). Static grep: only
  vlibc's `<../src/...>` routes (exempt). So no `expect:` line moves and no Viper or map can change [I for the maps: the pass only adds a refusal before the encoder; the implementer's full regeneration confirms].

## The design in five lines
1. New pass `report_program_files_read_as_system()` (new `src/backend/system_read.{h,cpp}`), called in `back_end()` before `check_annotations()` in a verify run; if it reports, flush and return (no annotation checks, no encoder, so no reliance on the macro channel's last-gate).
2. Walks the include tree iteratively; a record is refused when `full_name != NULL && from_system_include_dir` and the pure function `is_program_file_by_path` (new, `verify_config.cpp`: not system, not library, not vlibc source; an unresolvable path counts as program) says program.
3. One error per `#include` line that reached such a record (descendants of a reported record are covered), at `top->first_seq_number - 1` in the nearest unflagged ancestor, else the file's first position, else no position.
4. New tag `program_file_read_as_system` (diagnostics.def line, a `verifying.adoc` paragraph and example, an `error-messages.adoc` line, the rejected tests of section 4 of the part file, ~12 new selftest checks on the pure function).
5. About 150 added lines; macOS differs only in data (SDK directories, `/usr/local/include`); the new tests use repo-relative `<../tests/...>` through `<repo>/include`.

## Decisions I need (part file section 7)
1. `/usr/local/include` and `-I<system directory>`: refuse (my default, fail closed, user repair = quoted absolute path) or also make the driver pass `/usr/local/include` as plain `-I` (follow-up; I recommend a follow-up, owner's call).
2. One error per include line (chosen) or per canonical file.
3. End the run after the report (chosen) or continue like `reject_line_directives_pass`.
4. The exemption wording: library files + vlibc's sources by path (not "vlibc's sources only").

## Notes
- Probes: `build/m4.6/s4/edg-backend-sys/p1..p5`, `recs.py` (source-file records of an `--il_display`), `p3/fe.sh` (cerastes-fe with the driver's command line and the vlibc directories as `--sys_include`), `survey.py`.
- Existing gap, not made worse: `scripts/check_vlibc_headers.sh` compiles every `*.c` under `<vlibc>/src` only; a `*.h` there that no `.c` includes is compiled by nothing, while the exemption covers the whole directory.
- Not run: anything on macOS; Silicon (no probe needed it).
