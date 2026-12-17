# fix-design: questions 634 and 633 (edg-backend-fix, M4.6 session 5, 2026-12-17 ~23:15Z)

Claims are [R] (read in code, or output I produced this session: the command is named) or [I] (inferred). Nothing under the
worktree's `src/` was edited. The two designs were prototyped in a **scratch worktree**
`build/m4.6/s5/edg-backend-fix/proto-wt` (detached at 1c9b5526, its own build; `proto.patch` is the whole diff, 179 lines, two files:
`src/backend/encode.cpp`, `src/driver/verify_main.cpp`), so that every claim below is a measured one. The prototype is not the commit: the
code that goes in after the go file is the same shape with the unit tests' hooks added (section 3).

## Outcome

1. **634 (line directives): the walk over the source-file records works and changes no existing pin.** [R] Prototype binary vs the base
   binary over the whole rejection corpus: `rejections.py proto-rejections.txt --base base/rejections.txt` = **0 removed, 0 changed**
   against the 4312 base runs; the only additions are the 50 new tests of the test-mutators in the tree (7 are 634's, each matches its
   own pre-registered `expect:` line; 4 `lit_reject_*` MISMATCHes are Part C1's pre-registered tests, unrelated). The shapes that
   reached Silicon on base (a directive on the last line of a header: linemarker, `#line`, flag 1, flag 3, no newline after it, nested)
   are all refused, at the directive's line, one error each.
2. **633 (`/usr/local/include`): the change is one loop in `build_edg_command`, and it does less than the question hoped.** [R, container
   probes] A header in `/usr/local/include` that the **program's own text** includes (angle brackets or quotes) is read as the
   program's: an excess initializer (#1162) or a too-long string initializer (#1828) in it is an error again, and question 628's refusal
   no longer fires. A header there reached **through a system file** (vlibc's shim `#include_next <stdlib.h>`, a platform header that
   includes it) is **still refused** by 628's check, because the front end marks every file a marked file includes, whatever directory
   it is found in (`lexical.c:8159-8162`: `prev_ise->from_system_include_dir || dir_entry->system_include_dir`). The search order is
   unchanged. The record text must say both halves (section 2.4).
3. Two decisions for the orchestrator (section 4): D1 (a closing linemarker that resumes a *real* file is not a directive of its own:
   keep as today, one error per pair) and D2 (the line of a `#line` in a flagged file stays one late, as today: pins).

## 1. Question 634: `line_directive_in_verify` walks the source-file records

### 1.1 Why the lookup table misses it [R]
`il_header.seq_number_lookup_entries` has an entry per record **range**. The record of a directive on the last line of a file has an
empty range (`first_seq_number > last_seq_number`, e.g. `361..360`), and EDG reuses/recycles its entry when the includer resumes
(`il.c:3858-3869`, as SYS3 N2 inferred). `q16b.h`'s dump (`scripts/cerastes-fe.sh --c23 --il_display`, read with
`edg-backend-fix/srcfiles.py`): record R1 `q16b.h full_name NULL seq 361..360` is a child of the header's record, and **no lookup entry
names R1** (entries: `359..360 -> header`, `361..365 -> primary`). The record exists in the tree, so the tree walk sees it.
The same reason gives two more base defects that the walk repairs [R, `p634/base.out` vs `proto.out`]:
- a directive on the **primary's own last line** is reported one line early (`p_line_last.c`: directive on L3, error at L2): the
  record's first sequence number lies at "end of source" and maps to the last line, then the pass subtracts one. (A directive in the
  middle of a file is reported at its own line.) Decision 0011's rule and invariant 7: the directive's line. **The fix places it at the
  directive's line.** Effect on existing pins: none, no pin has a directive on a last line (all 10 pins are mid-file: `rejections.txt`
  lines for `reject_line_directive.c` @9, `reject_header_line_directive.c` header:5, `reject_header_system_header_pragma.c`
  header:2, `sysroute_linemarker_pair.c` @8, `sysroute_linemarker_pair_system.c` @9, `string_src_hash_line.c` @12; measured: 0 changed);
- a record with **two lookup entries** (a directive followed by an `#include`: the record is resumed after the included file) is visited
  twice, and the second visit reports a line that is no directive's (`s_include_after_pair.h`: base 2, 4, **5**; directives on 2 and 4;
  proto 2, 4). One record, one error.
- two directives in a row at a file's end (`h_two_last.h`: base reports only the first; proto both).

### 1.2 The walk and the identification of a directive's record [R]
**Walk.** From `il_header.primary_source_file`, over `->next` at the top level (the primary and its continuations: question 628's pass has
already refused every other top-level shape as `internal_inconsistency` before this pass can run), and for each record over
`first_child_file` / `->next`, iteratively, in include order (as `system_read.cpp` does), once each (a record met twice is
`internal_inconsistency`, the same message and flag as `system_read.cpp`; `seen` also stops a cycle). Every record is visited, below
a directive's record too (the includes after a pair hang below the clone of a directive record: `s_include_after_pair`).

**Identification (positive).** A record is a directive's record **iff `full_name == NULL`** (`il_def.h:150`: "NULL for entries generated by
#line directives"). Which records have no `full_name`? From the code: `record_start_of_source_file` is called with a NULL `full_name` from
exactly two places, `proc_line` (`preproc.c:2610`: `#line`, a linemarker, each flag, also a linemarker that opens a pair) and
`process_gnu_system_header_pragma` (`preproc.c:3799-3811`: the pragma, only when the file is not already flagged); a clone of such a record
(`clone_current_input_file`, `lexical.c:8369`: a struct copy) has no `full_name` either; every other producer passes a name (an include,
`lexical.c:8228`; a module source file, `il.c:4089`, its own name; an assembly, Microsoft only). So: every record with no `full_name` is a
directive's or the pragma's, and the pass **refuses each** (or skips it only where it stands in a system file, below): nothing is skipped
for being unrecognised. A record with a `full_name` is a file (primary, include, or a continuation).

**The one directive that makes no record of its own.** A closing linemarker that *resumes a real file* (`# 4 "<the file's own display name,
spelled exactly>" 2`, `gcc -E` output) makes `clone_current_input_file` copy that file's record **with its `full_name`**: the primary's
continuation (SYS2 S1), or, in a header, a sibling of the header's record (`e_pair_exact.h`: R2 header, R3 its clone, R1 the opener below
R2). It is the second half of a pair, and the pair's **opener is a record with no `full_name`** (clone-of-real requires an active
directive: `proc_line` takes the resumption branches only under `curr_ise->assoc_il_file != curr_ise->assoc_actual_il_file`, `preproc.c:2540`,
`2556`, i.e. an earlier directive record is in force). The pass refuses the opener, as today: one error per pair
(`sysroute_linemarker_pair.c` is pinned at exactly L8, not L14). Probes `e_pair_exact*`, `e_flag2_only_exact`: base = proto (the opener,
line 2, only) [R]. A closing marker spelled any other way (a `2` flag with a different name, all header probes `s_*`, `h_pair_last`) makes a
record with no `full_name` and is refused on its own line (`s_nested.h`: four directives, four errors on base and on proto). **D1**.

### 1.3 The place of a directive [R]
For each record R with no `full_name`:
- **The file it stands in** = its nearest ancestor with a `full_name` on the DFS path (`file`). This is the physical file: `parent_sfp` is
  `curr_ise->assoc_actual_il_file` or a clone of the entry above (`preproc.c:2609-2617`), and a pragma's parent is `actual_sfp`. A record
  with no such ancestor cannot be placed: reported with no position (fail closed, as today for `phys == NULL`). The system decision is
  taken on `file->full_name` (canonical path, `is_system_file(...)`): a directive in a system file stays accepted (as today, decided by
  path), a library file's is refused.
- **The line** = `conv_seq_to_physical_file_and_line` of the directive's own sequence number: `first_seq_number - 1` (a `#line` or
  linemarker record starts on the line after it), or `first_seq_number` for the pragma (a pragma's record starts on its own line, measured
  in session 4). Which one: `pragma_like = f->from_system_include_dir && f->file_name == file->file_name` (strcmp), exactly today's
  test (it also holds for a `#line` that keeps the name in a flagged file: a library file's, "reported with the pragma's message", test
  `test_a_line_directive_in_a_library_header_is_rejected`, which allows either tag; **D2**: the line of such a directive stays the line after
  it, as today, `lib_line.h:9` for a directive on line 8, identical on base and proto [R]). For a pragma-like record the candidates are `first`,
  then `first - 1` (a `#line 7` on the last line of a flagged file: `first` lies in the includer); the first whose file has the same
  `full_name` as `file` is taken; none: reported with no position. A non-pragma-like record has the one candidate `first - 1`.
- `seq` (the diagnostics' sort key) stays `first_seq_number`, the value `e->first` had: the order of every output with several
  errors is unchanged.
- The report is made once per record, so no identical report is repeated (`report_at` also de-duplicates identical reports).

Every record has a determinate tag: `system_header_pragma_in_verify` for `pragma_like` (text unchanged), `line_directive_in_verify`
otherwise. **Tags, lines and texts of the ten existing pins: identical** (`rejections.py --base`: 0 changed, 0 removed). The two
`system_header_pragma_in_verify` pins (`reject_header_system_header_pragma.c`, `ghost_reject_header_pragma.c`,
`lemma_reject_system_header.c`'s) are in that run [R].

### 1.4 Order with question 628's pass [R]
`back_end.cpp:37` runs `report_program_files_read_as_system()` first; when it reports anything the run ends before `verify_encode()`
(`back_end.cpp:53`), so `reject_line_directives_pass()` (first thing in `verify_encode`) runs only after 628's pass reported nothing.
That is unchanged. `system_read.cpp:90`'s comment ("refused afterwards by `line_directive_in_verify`, which runs because this pass then
reports nothing") **still holds**, and now holds for every shape: a continuation of the primary implies an opener record with no
`full_name` (1.2), which the walk finds whether or not it has a lookup entry. 628's own message for a marked file below a pair stays. The
two passes share the tree and the `seen` rule; the new pass cannot meet a top-level record 628's pass refused (the run has ended).
Comments to touch: `system_read.cpp:86` (SYS3 N1: "or a `#line` directive" is wrong: a standard `#line` never clones) and
`encoding.md`'s line about it: edit with the commit (my files: `system_read.cpp` is under `src/backend`).

### 1.5 Probes (build: prototype; base = `base/bin`; all runs `--cerastes_verify_selftest=silicon_timeout`, no Silicon; every file under
`build/m4.6/s5/edg-backend-fix/p634/`; digest `base.out` / `proto.out`; one line per run: `file:line:tag`)
| probe | shape | base | prototype |
|---|---|---|---|
| `q16b.c`/`.h` | header's last line `# 7 "q16b.h"` | exit 3 (Silicon) | `q16b.h:2` line_directive |
| `h_line_last` | header's last line `#line 7` | exit 3 | `h_line_last.h:2` |
| `h_line_last_named` / `h_marker_last_named` | `#line 9 "other.h"` / `# 7 "other.h"` last | exit 3 | `:2` each |
| `h_marker_last_flag1` | `# 1 "x.h" 1` last | exit 3 | `:2` |
| `h_line_last_nonl` | `#line 7` last, **no newline** (warning #1-D) | exit 3 | `:2` |
| `s_flag2_alone_last` | `# 2 "<name>" 2` last | exit 3 | `:2` |
| `h_pair_last` | opener L2, closing `2` last (L4) | `:2` only | `:2`, `:4` |
| `h_two_last` | `#line 5` L2, `#line 9 "z.h"` L3 | `:2` only | `:2`, `:3` |
| `h_pragma_last` | `#pragma GCC system_header` last | pragma `:2` | pragma `:2` (same) |
| `h_line_mid`, `s_same_name`, `s_flag3`, `s_nested` (4 directives), `s_line_then_marker`, `s_pragma_then_line` | mid-file shapes | as shown | **identical** |
| `s_include_after_pair` | directive then `#include` | `:2 :4 :5` (5 bogus) | `:2 :4` |
| `p_line_last`, `p_marker_last`, `p_marker_named_last`, `p_flag1_last` | directive on the primary's last line (L3) | `:2` (one early) | `:3` |
| `p_pair_last` | primary pair: opener L3, closing L5 | `:3 :4` (4 bogus) | `:3 :5` |
| `e_pair_exact`, `e_pair_exact_last`, `e_pair_exact_inc`, `e_flag2_only_exact` | closing marker spelled as the header's exact display name (clone of a real record) | `:2` only | `:2` only (**same**: D1) |
(`.c` probes run in c23 and c++20; the table gives c23; c++20 identical.) `q16.c` (rebuilt: `q16b.h` included, then `int arr[2] = {1, 2, 3};` in the includer): base and prototype alike report only the includer's #1162 at L3 (c23; c++20 #146): the flag does not leak, and the front end's error ends the run before the back end, so the header's directive is not reached there [R, `p634/q16.c`]. `lib_line_use.c` (library fixture, both modes): base = proto = `lib_line.h:9
system_header_pragma_in_verify` [R]. **A directive in a system header stays accepted** (container, `p633/e_dir.c`: a system header
`/usr/include/zz_dir.h` with `#line 5` mid-file and `# 7 "zz_dir.h"` as its **last line**, and `zz_pragma.h` with the pragma): exit 3 (Silicon
hook) on base and on the prototype, both modes [R].

Rejection corpus: see Outcome 1. VIR self-test, regeneration: **not run on the prototype** (they are the freeze's proofs, section 2 of my
briefing); the change touches no encoding path (one pass of `verify_encode`, whose only output is diagnostics), so every program's Viper
must be identical: regeneration will show it.

### 1.6 Files and text for the commit (after the go file)
`src/backend/encode.cpp` (the pass, ~100 lines; code as `proto.patch`, restyled with `scripts/format.sh`; two comment fixes in
`system_read.cpp`), `internal/encoding.md` (the "Not covered" sentence at line 2623 and the walk description near 2537/2620 lose
"a record the front end made for a `#line`... (refused above)" caveats; a new paragraph for the pass: tree walk, identification, the
place, D1), decision 0011 item 4 (the orchestrator): replace "Older than this sub-item and listed: a linemarker on the last line of a
quoted program header is not refused ... (re-read SYS3 N2 ...)" by the rule (every record with no `full_name`, found by walking the
tree); and `doc/` has no sentence about this (grep: `verifying.adoc` names the rule only through 628's paragraph, not N2).

### 1.7 What the 634 tests must contain (test-mutator)
The seven already written by test-mutator-c (`reject_header_linemarker_last{,_system_flag,_nested}.c`, `reject_header_line_last.c`,
`reject_line_directive_last.c`, `reject_linemarker_last{,_nl}.c`) all pass on the prototype with their own `expect:` lines (rejections
run above: no MISMATCH among them) [R]. They cover the last-line header shapes and the primary's last line (invariant 7). To add:
(a) **two directives at a header's end** (`h_two_last`: both lines, the one-error-per-directive rule); (b) **a directive then an include**
(`s_include_after_pair`: exactly two errors, not three); (c) **`primary pair`: the closing marker's line** (`p_pair_last`: L3 and L5);
(d) **a system header's last-line directive stays accepted**: no repository test can hold it (the system directories are not writable);
it is proven by the container probe (a/e) only, say so in the report; (e) **the no-newline header** (`h_line_last_nonl`) cannot be a test
(warning #1-D in the header); direct run above. Each new rule has its must-verify twin: `tests/scalar/header_use.c` (named).

## 2. Question 633: `/usr/local/include` as an ordinary directory

### 2.1 The front end's search order [R]
`--sys_include=X` and `-I X` add to **one list in command-line order** (`cmd_line.c:10840-10853`: both option kinds call
`add_to_include_search_path(dir, system?)`; the default directories come after, `cmd_line.c:12845`). Angle includes search that list (the
`-I-` boundary is not used by the driver); quoted includes search the includer's directory first, then the same list;
`#include_next` continues after the directory the current file was found in. An ordinary entry between system entries keeps its
place. The flag differs only in the file record (`dir_entry->system_include_dir`, `lexical.c:8159-8162`) and in `remove_duplicate_include_dirs`
(GNU mode: a `-I` of a name that is also `--sys_include` is dropped with warning #1819, `cmd_line.c:12850-12855`, `host_envir.c:457-533`;
two `-I` entries of one directory: the later is dropped). **Probes** [R] (container, below): with `/usr/local/include` in place the order of
the list is `[shim, vlibc include, clang resource, /usr/local/include, /usr/include/x86_64-linux-gnu, /usr/include, cerastes include/]`
(prototype's `--cerastes_print_edg_command`: line 6 `-I/usr/local/include` between the `--sys_include` of the clang resource directory
and of `/usr/include/x86_64-linux-gnu`); `f_order.c` includes a name that exists in both `/usr/local/include` and
`/usr/include/x86_64-linux-gnu` and one that exists only in the latter: the first is the former's, the second is found: **accepted,
order kept** on the prototype; on base the same program is refused (628, the former's file is "system").
`b_stdlib.c`: a `stdlib.h` in `/usr/local/include` (`#define UL_STDLIB 1` + `#include_next <stdlib.h>`) and a program that includes
`<stdlib.h>`: the shim is found first (its directory precedes), its `#include_next` reaches `/usr/local/include/stdlib.h`, **as on base**: the
same refusal at the include line, naming `/usr/local/include/stdlib.h`, both before and after the change [R]. So the shim keeps reaching the
platform's header and is never skipped or shadowed by a file there in a way the path rule does not see: such a file is refused.

### 2.2 The change
In `build_edg_command`, the loop over the scraped directories (`verify_main.cpp` ~535): a directory whose canonical path equals
`canonical_path("/usr/local/include")` (the same canonical rule `system_directories` uses, `verify_config.cpp:58`; a missing directory:
nothing changes) is pushed as `-I<dir>` at its place, every other as `--sys_include=<dir>`. For testability the loop becomes
`platform_include_options(dirs, user_dir)` in `verify_config.{h,cpp}` (beside `system_directories`), with the one constant
`user_system_directory()` shared by both (so the rule is written once). `--cerastes_print_edg_command` (probe mode) prints the same
(`-I/usr/local/include` in place). The walk mode (`cerastes-fe.sh`, `cerastes-fe`) keeps `--sys_include` for every scraped directory: left as
it is (it is IL evidence; its file decision is the front end's flag, `annotation_checks.cpp:1995-2001`).

### 2.3 Container probes [R: `edg-backend-fix/ctr633.sh`, `ctr.sh`, `p633/`]
`docker run --init --rm -u 0` of the local image `cerastes-s5:runner` (Ubuntu 26.04, no `ubuntu:26.04` tag is present locally; the same
image the CI-runner work built), the worktree read-only at the same path, the probe directory writable, the host's `/usr/lib/llvm-21`
read-only (the image has no libc++ headers), a writable `/usr/local/include` and `/usr/include` of the container's own. Run through the
regeneration hook (no Silicon). Base binary = `base/bin`, prototype = `proto-bin2` (633 and 634). Each probe in c23 and c++20
(`p633/base.out`, `proto.out`, `*.dashI.out`):

| probe | what | base | prototype |
|---|---|---|---|
| (a) `a_exc.c` | `<ul_exc.h>` in `/usr/local/include`: `static int a[2] = {1,2,3};` | c23: 628 refusal at the include line; c++20: #146 | c23: **#1162 in the header** (the error is back); c++20: #146 |
| (a) `a_str.c` | `char s[2] = "abc";` | c23: 628 refusal; c++20 #144 | c23: **#1828 (tag 144-D in the digest) in the header**; c++20 #144 |
| (a) `a_ok.c`, `a_ok_quoted.c` | an ordinary header, angle / quotes | 628 refusal | **accepted** (exit 3 = Silicon hook), both modes |
| (a) `a_marker.c` | a header there whose last line is a linemarker | 628 refusal | `line_directive_in_verify` at the header's line 2 (634 and 633 together) |
| (b) `f_order.c` | a header in `/usr/local/include` and in `/usr/include/x86_64-linux-gnu`; one only in the latter | 628 refusal | accepted: `/usr/local` first, the later directory still searched |
| (b) `b_stdlib.c` | shim `#include_next <stdlib.h>` finds `/usr/local/include/stdlib.h` | 628 refusal naming it | **same refusal** (the shim's includee is marked) |
| (c) `c_sys_ok.c`, `c_sys_exc.c` | a system header (`/usr/include/zz_sys*.h`) includes `<ul_ok.h>` / `<ul_exc.h>` from there | 628 refusal (c++20 exc: #146) | **same** (the flag is inherited from the includer) |
| (d) `-I/usr/local/include` on the command line | every probe again | identical to without it (still refused: the `--sys_include` entry won, the user's `-I` is dropped) | identical to without it (the user's `-I` is the later duplicate of the same ordinary directory: dropped, silently) |
| system header directives | `e_dir.c`, `e_pragma.c` | accepted | accepted |
All 11 probe programs x 2 modes x {no option, `-I/usr/local/include`} x {base, prototype}: `p633/*.out`.

### 2.4 Consequences for the record text (decision 0011 item 4; the orchestrator writes it)
1. The sentence "a header in `/usr/local/include` is therefore refused; making the driver give that directory ... is offered as a later
   item (question 629)" becomes: the driver gives `/usr/local/include` to the front end as an ordinary directory, in its place in the
   list; a header there that the program's own text includes is read without the relaxations (an excess initializer, a too-long string
   initializer, a multi-character literal, a `register` array are errors again) and is verified like any user header.
2. **What is still refused**: a header there that is reached *through a system file* (a platform header, vlibc's shim `#include_next`, a
   header under a system directory that includes it) is marked by the front end (a file included by a marked file is marked), so it is
   the program's file read as a system file, `program_file_read_as_system`, as before. The shadowing of a platform header name
   (`/usr/local/include/stdlib.h`, `string.h`) is therefore refused, not read.
3. `-I/usr/local/include` is the ordinary directory, once, at its place (not at the end).
4. `verifying.adoc:149` (user doc, my files do not include `doc/`): "so does a header in `/usr/local/include` (a user directory to
   cerastes, a system directory to the front end)" is no longer true as written; it stays true only for the through-a-system-file case.
5. `internal/encoding.md:2623` ("Not covered: ... the choice of the driver to pass `/usr/local/include` as a system directory ...
   question 629") is replaced (mine, with the commit); `encoding.md:2537` mentions the by-path rule (unchanged).

### 2.5 Every consumer of the command line (grep of `src/ scripts/ tests/ doc/ internal/encoding.md`, `usr/local/include` and
`print_edg_command`) [R]
| hit | what changes |
|---|---|
| `src/driver/verify_main.cpp` loop (~535) | the change |
| `src/driver/verify_main.cpp:530,898-912` `probe` mode / `--cerastes_print_edg_command` | prints `-I/usr/local/include` in place; nothing else |
| `scripts/check_vlibc_headers.sh:55` reads those words as the compile command of vlibc's headers | none (an empty ordinary directory: inert); run in the freeze's proofs |
| `scripts/test_run_tests.py:20729,20736` (`edg_words`, `system_directory_of`: reads `--sys_include=` words that hold `stddef.h`) | none (`stddef.h` is not in `/usr/local/include`) |
| `scripts/cerastes-fe.sh`, `cerastes-fe` walk mode | left as they are (above) |
| `src/driver/selftest.cpp:104-105,148-151` (`system_directories`) | unchanged cases; **new cases** for `platform_include_options` (section 2.6) |
| `src/backend/verify_config.{h,cpp}` (`system_directories`'s "user" list) | one shared constant; same behaviour |
| `src/backend/annotation_checks.cpp:1796,1995` comments | unchanged (they already read `/usr/local/include` as the program's by path) |
| `doc/modules/ROOT/pages/verifying.adoc:149` | text, item 4 above (the `doc/` owner) |
| `internal/encoding.md:2537,2623` | text (mine) |
| `tests/`, goldens | no hit |

### 2.6 What repository tests can show it, honestly
`/usr/local/include` is empty and not writable here and in CI, and no repository test may write there, so **no repository test reads a file
from that directory**; the proof that the relaxations are gone is the container (2.3), reproducible by `edg-backend-fix/ctr633.sh` (a root
container; documented in the report, not part of `check.sh`). What can be in the repository: (1) a driver self-test case (`cerastes
--selftest`) on `platform_include_options(dirs, user_dir)` with a temporary tree: the user directory comes out as `-I<dir>` at its position
between two `--sys_include=` entries, a missing directory and a non-matching one stay `--sys_include`, two spellings of one directory (a
symlink) both match (the canonical rule); (2) a `scripts/test_run_tests.py` unit test (class `SystemIncludeRouteTests`, as `edg_words`):
`--cerastes_print_edg_command <mode>` has `-I/usr/local/include` and not `--sys_include=/usr/local/include`, when the directory exists
(`skipTest` otherwise), and the words around it keep the platform's order; (3) the must-verify/must-fail *pair* the owner asked for
(question 633): a **pair at the driver level**: (3a) must-fail: the program of `a_exc.c` is refused as before for a program that reaches a
header through `-I<system dir>`; that is existing coverage (`test_dash_I_of_a_system_directory_makes_the_programs_include_a_refusal`);
(3b) must-verify: the twin through a directory that is not a system directory (existing). A pair that reads a file from
`/usr/local/include` itself cannot exist: **say so in the report to the owner**.

## 3. After the go file, in order (634 commit, then 633 commit)
634: port `proto.patch`'s `encode.cpp` hunk to the worktree (formatted), the two comments in `system_read.cpp`, `encoding.md`; build; freeze
`frozen/f634`; proofs as the briefing (selftest 294, VIR self-test = base, format, regen vs `base/vpr`: every program's .vpr and map identical,
rejections/rejtexts: 0 changed 0 removed, only new pins added, probes again, the 7 + new tests with the test-mutator). 633: `verify_main.cpp`,
`verify_config.{h,cpp}`, `selftest.cpp`, `encoding.md`; freeze `f633`; the same proofs plus the container probes on the freeze.
Prototype caveat: `proto-wt` is a detached scratch worktree (symlinks into this one for `third_party/*`, `tests`, `include`); I remove it
(`git worktree remove --force`) when the real build is done.

## 4. Decisions for the orchestrator
- **D1**: a closing linemarker that resumes a real file (clone with a `full_name`) is not reported separately; the pair's opener is. Keeps
  every pin (`sysroute_linemarker_pair.c` @8 only). The alternative (a second error at the closing marker) would change the pins of the
  pair tests (an added line each) and is not needed for soundness (the opener always exists, 1.2). Recommend keep.
- **D2**: `#line` / marker in a flagged (library) file: the line stays the line after it, tag pragma (as today, test accepts either tag).
  Recommend keep (a change would be a pin change in a non-pinned shape; it is cosmetic).
- Nothing else blocks the go: the 634 commit is a diagnostic-only change in one pass (no Viper change expected), the 633 commit a one-loop
  driver change that is inert when `/usr/local/include` is empty (every program's Viper unchanged is the regeneration's claim).
