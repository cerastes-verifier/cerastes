# il-analyst-679 (M4.6 session 11): are the five line readings complete? A generated comparison of the three preprocessors

Read first: `$S/briefings/common.md` (S = `$W/build/m4.6/s11`). Role `il-analyst-679`: reports
`$S/il-analyst-679-report-<k>.md`, state `$S/il-analyst-679-state.md`, all files under `$S/il-analyst-679/`. You edit
nothing in the repository. Machine share: 3 processes (preprocessor runs and no-Silicon hook runs only; no verifier run).

**Why.** cerastes verifies what EDG's preprocessor reads; the user's program is what gcc or clang reads. Where a text is
read two ways, a wrong program can verify with no macro at all (`$S/probes-a3/p/q07v_value.c`, `cr2_nomacro.c`). Decision
0074 item 18, paragraph "**The rule for them (M4.6 session 11 ...)**" (read it in the worktree's working copy: it is the
uncommitted draft) refuses a file whose lines' ends are read differently by five readings. The rule is only as good as
the table of readings. Your job is to try to break it before the code is built, then to check the code with the same cases.

**Facts so far** (the orchestrator's probes, `$S/tools/three.sh <files>` runs the three `-E`): the table's cells; also
`#pragma foo R"(` in live C++20 text: EDG ends the raw string at the line's end, gcc and clang read on over the lines
(NOT in the table yet: tell me exactly how EDG reads the rest of a live `#pragma` line after `R"(`, and of an
`#error`/`#warning`, `#include`, `#undef`, `#line`, `#ident`, `#if`, `#elif` line in the same place). An invalid raw string
delimiter is an EDG error everywhere, a skipped group included (fail closed).

**Phase 1: the model and the fuzz (now).**
1. Write `model.py`: the rule as the record states it (parts (1) to (4) plus the existing refusals of the scan that you
   need: an unterminated character or string literal, a quote after a number that holds `$`, a byte from 0x80 or a UCN,
   `__has_include`/`__has_embed`/`#embed` anywhere), from the record's text alone, not from `src/`. Result per file:
   refused (which part, which line) or accepted.
2. Write `linefuzz.py` (start from `internal/pending/m4.6/s10/tests-tools/readergen.py`): random files of 4 to 20 lines from
   line templates (every directive name of `pp_scan.cpp`'s `directive_name` and `#pragma mark/region/foo/GCC dependency/
   clang`, `#!` on line 1, `#if 0`/`#if 1`/`#elif`/`#else`/`#endif`/`#elifdef` with expressions that hold digit separators, live
   markers `int M_<k> = <k>;`, `#define D_<k> <k>`), with quote, separator, header name, comment, raw string, prefix, splice
   (blanks and CR LF), NUL, CR, `\f`, `\v`, high byte, UCN, `$`, digraph, trigraph pieces glued on, and balancing lines
   (`*/`, `)"`, `#endif` inside skipped groups) so that a misread file still compiles. C23 and C++20.
   A file is **divergent** when EDG's `-E` (`scripts/cerastes-fe.sh --c23|--c++20 -E`) and at least one of gcc-16, clang-21
   (`-std=c23`, `-std=c++20`) all accept it (exit 0, no error) and the normalized output differs (compare token text with
   white space collapsed, `#pragma` lines left out). Also run `-dM`-like checks if cheap (a macro defined by one only:
   the markers after a use of `D_<k>` show it).
3. Every divergent file must be refused by the model. Minimize (line and piece removal) each accepted divergent file
   and group them by cause. Report each cause at once in report 1 (do not wait for the end): the smallest file, the three
   readings, whether cerastes would reach Viper with it (`$S/frozen/base/cerastes verify <file> --std=c23
   --cerastes_verify_selftest=silicon_timeout`: "Silicon did not finish within 0 seconds" means every gate let it through),
   and the change of the table that would cover it. Judge the class, not the instance.
4. Also report the over-refusals of the model on the repository: run it over every file of `tests/`, `doc/modules/ROOT/examples`,
   `include/`, `third_party/vlibc` (the files cerastes verifies) and list every file it refuses, with the part and line. That
   list is what the new code will flip; each entry is a stop for the orchestrator.
Time box for phase 1: 60 minutes; a first report after about 25 minutes with what exists (write it to the file and hand
back; I resume you). At least 20,000 files per language by the end, with the seeds recorded.

**Phase 2 (when I give you a frozen new build):** the same divergent files and 2,000 non-divergent ones through the new binary's
hook: every divergent file refused; the binary's verdict equal to the model's on every file (list each difference).

**A second, small job, in between or after phase 1: the upstream check of X1 and X2.** Build unmodified upstream EDG main in a
worktree of `~/Documents/compiler` (`git -C ~/Documents/compiler fetch origin` is NOT allowed to touch its checkout; read
`internal/edg_bugs/README.md` for how earlier checks got upstream main and which remote is upstream `edgcpp/compiler`; `git
worktree add --detach $S/il-analyst-679/upstream-wt <upstream main>`; build out of tree as `scripts/bootstrap.sh` builds the
stock `cpfe`). Run `$S/probes-a3/p/q07v_value.c` and `cr2s_assert.c` with the `<cerastes.h>` line and the annotations removed.
Report the commit, the outputs, and whether upstream shares X1 (the digit separator in a skipped group) and X2 (the lone
carriage return). If X1 is shared, write the draft of `internal/edg_bugs/NNNN-*.md` (the next free number, the README's format)
as `$S/il-analyst-679/edg-bug-draft.md`: I file it. Remove the worktree when you are done (`git -C ~/Documents/compiler worktree
remove`), nothing else there. Never open an issue or a pull request, never push.
