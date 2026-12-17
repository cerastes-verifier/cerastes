# Part SYS (question 628): a program file the front end read as a system file is refused: design

Role `edg-backend-sys`, M4.6 session 4, design phase (no `src/` edit; waits for `build/m4.6/s4/GO-SYS`).
Probe binary `build/m4.6/s4/frozen/s3end/` (= the worktree at `879d402d` + V2's working tree). Scratch: `build/m4.6/s4/edg-backend-sys/`
(`p1`..`p5` probes, `p3/fe.sh` = `cerastes-fe` with the driver's own command line and the vlibc directories as `--sys_include`,
`recs.py` = the source-file records of an `--il_display` listing, `survey.py` = the corpus survey of section 3).
Marks: [R] read in code or output of this session, [I] inferred.

## 0. Outcome

One new pass, run first in `back_end()` of a verify run, walks the include tree of the unit and refuses every source-file record that
(a) the front end flagged `from_system_include_dir` and (b) cerastes verifies as the program's own by path (not a system file, not a
library file, not one of vlibc's own source files). It reports `program_file_read_as_system` (new tag) once per `#include` line that
reached such a file, at that line in the nearest file the front end read as the program's own, and ends the run (no annotation checks,
no encoder) so that nothing reads the relaxed text. No EDG change. No existing test or doc example is affected (survey, section 3: 8735
sources in C, 6821 `.c` tests again in C++20, none has such a record). No Viper or map can change: the new rule only adds a refusal
before anything is encoded.

Corrections of the briefing's wording that the record text must carry:
- The exempt class is **library files and vlibc's source files**, not vlibc's source files alone. `<vlibc>/include/vlibc/string.h` is flagged
  system by the front end and verified by path (`is_system_file` is false for a library file, decision 0046 item 3) [R `p3/il_v.txt`
  records of `vlibc/string.h`; `verify_config.cpp:139-165`]: without the library exemption every program that includes `<string.h>` is refused.
- The disagreement is wider than `<../..>`: any route by which the front end sets the flag on a file that the path rule calls verified
  (section 1.4). `-I<a system directory>` and `/usr/local/include` are two of them (questions 1 and 2 below).

## 1. The IL fact

### 1.1 What is read

`a_source_file` (`third_party/edg/src/il_def.h:137-236`) has one record per file read, in a tree (`first_child_file` / `next`; the primary
file is `il_header.primary_source_file`). The fields that matter [R il_def.h]:
- `full_name` (:150): the file's actual name, NULL for a record that a `#line`, a linemarker or `#pragma GCC system_header` made (those are
  children of the file they appear in; `reject_line_directives_pass`, `encode.cpp:42846-42898`, already refuses them in a verified file).
- `is_include_file` (:195), `included_by_system_include` (:199, TRUE for the `<...>` form, whatever directory found it),
- `from_system_include_dir` (:218-225): "found in an include directory marked as a system include directory ... also set for a file
  included using an absolute path name by a file that has its from_system_include_dir flag set". **This is the flag.**
- `first_seq_number` / `last_seq_number` (:158): the file's sequence-number range; the child's `first_seq_number - 1` is the line of the
  `#include` in the parent (checked below).

How the front end sets it [R lexical.c:8155-8161, `push_input_stack`]: TRUE when the including file has the flag **or** the search-path entry
that found the file is a system directory (`dir_entry->system_include_dir`). So it is inherited by every file a flagged file includes, by quotes
or angle brackets alike. The primary file is never flagged (it has no includer and no directory entry; the only code that forces the flag is the
Microsoft `vccorlib.h` preinclude, `preproc.c:1818`). `seq_is_in_system_header(seq)` (`il.c:4871-4883`) reads the flag of the **logical** record
of a sequence number (physical_line = FALSE); cerastes reads the **physical** record (`physical_file(seq)`, `il_query.cpp:93`) when it needs it
(`reject_line_directives_pass` reads `f->from_system_include_dir` of the lookup entry's record; `annotation_checks.cpp:1794` for a directive).
In a verify run `seq_is_in_system_file` (render.cpp:142) and `seq_in_verified_file` (il_query.cpp:124) never read the flag: they decide by path
(0011 item 4). So today nothing in cerastes compares the two answers; that comparison is this pass.

### 1.2 What the front end does with it (why it matters)

A diagnostic whose position is in a flagged file is dropped or softened (`error.c:3621`, `:3651`, `:3701`, `:4010`; warnings are suppressed,
discretionary errors downgraded; `decls.c:2467`, `:4658`, `:9826`, `:12742`; `symbol_tbl.c:4921`). The driver promotes four warnings to
errors (`verify_main.cpp:597-630`): #1162, #1828, #1422, #138; with the flag set they never print. Reproduced on `frozen/s3end` through
the regeneration hook (`--cerastes_verify_selftest=silicon_timeout`: exit 3 "Silicon did not finish within 0 seconds" = the encoder ran to
the end with no diagnostic):

| header content | `#include "h.h"` (quotes) | `#include <../<repo path>/h.h>` through `<repo>/include` |
|---|---|---|
| `int f(void){ int a[3] = {1,2,3,4}; ...}` (C) | error #1162 | **no diagnostic, encoded** (`p2/sys_1162.c`) |
| `char t[2] = "abc";` (C) | error #1828 | **encoded** (`sys_1828.c`) |
| `int m = 'ab';` (C) | error #1422 | **encoded** (`sys_1422.c`) |
| `register int r[3]; r[0] = 0;` (C) | error #138 | **encoded** (`sys_138.c`) |
| construct-free function (C) | verifies | encoded (`sys_free.c`) |
| `int m = 'ab';` (C++20) | error #1422 | **encoded** (`sysx_1422.cpp`) |
| `int a[3] = {1,2,3,4};` (C++20) | #146 | #146 (a hard error in C++ is not dropped) |
| `char t[2] = "abc";` (C++20) | #144 | #144 |

In C++ only #1422 (and the discretionary #144/#167 for `int **` to `const int **`, which the audit table shows the encoder refuses itself) is
the finding's class; the rule is the route, so the C++ construct-free and #1422 tests cover it.

### 1.3 The records, measured (`recs.py` over `--il_display`; `FLAG` = `from_system_include_dir`)

```
p1/main.c  (C23)                        first/last seq
  quote.h                                 2..2      include                (no flag: a quoted include of the primary's directory)
  ../build/.../p1/u.h  (<..> through include/)  4..4  include angle FLAG     <- the finding
  string.h  (<string.h>)                  6..2586   include angle FLAG       (a real system header: path says system: unchanged)
p4/main.c and p4/main.cpp (both modes, same output)
  ../build/.../p4/u2.h  (<..>)            2..4      include angle FLAG
    w.h  ("w.h" written inside u2.h)      3..3      include FLAG              <- inherited: quotes, no `angle`, still flagged
tests/vlibc/string_src.c (C23, vlibc dirs as --sys_include, as `cerastes verify`)
  ../src/string.c  (<../src/string.c>)    9..3842   include angle FLAG       (vlibc source file: exempt)
    vlibc/string.h                        34..3413  include angle FLAG       (library file: exempt)
      string.h (include_next, glibc)      52..2632  include angle FLAG       (system by path)
        ... platform headers ... include/cerastes.h (system by path, exact file)
p5/main.c   `-I<p5/inc> -I/usr/include`, #include <g.h>, <stdlib.h>
  g.h  (<g.h> through the user -I directory)   2..2   include angle          (angle but NOT flagged: `included_by_system_include` is no flag)
  stdlib.h                                4..4913   include angle FLAG       (the front end warns #1819 "specified as both a system and non-system
                                                                             include directory -- the non-system entry will be ignored")
```
The include line of a record is `first_seq_number - 1` in its parent: `u.h` first 4 = line 2 of `main.c` (line 1 is seq 1, `quote.h` took seq 2, line 2 is
seq 3 ... the arithmetic matches in `p1`, `p4` (`u2.h` first 2: the include on line 1 of main.c is seq 1; `w.h` first 3: the include on line 1 of u2.h is seq 2)
and `string_src.c` (`../src/string.c` first 9, the directive on line 8 after the seven comment lines... = seq 8) [R]. The implementer must still check
`physical_file(first_seq_number - 1)` is the expected parent record and fall back (section 2.4) when it is not.

### 1.4 Every route that gives a path-verified file the flag (all fail closed under the rule; the first two are probed)

1. An angle include that leaves a system directory with `..` (`<../x/h.h>`), and a symlink inside a system directory pointing out of it: the
   directory entry is system, the canonical path is the program's (`p1`, `p2`, `p4`; C and C++).
2. A file that a flagged file includes (quotes, angle, absolute path), whatever the file's own directory: the flag is inherited (`p4` `w.h`). This
   includes a program file that a system header includes by name when only a user `-I` directory has it (`lexical.c:8159`; the command line puts the
   user's `-I` last, so a system directory that has the name wins first; with `-I` first the user's file wins and is flagged: `p3/il_b2.txt`, where
   #1162 in it is silent and an unrelated #3369 is not).
3. `-I<dir>` of a directory that is also a system directory: EDG keeps the system entry (#1819), and `system_directories` (`verify_config.cpp:48`)
   removes that exact directory from the system list, so the path rule calls its files the program's (`p5`; today `cerastes verify -I/usr/include`
   fails with dozens of unsupported-attribute errors from the SDK's headers, so no program verifies this way; but `-I<clang resource dir>`
   with `<stddef.h>` fails the same way, and a header-only-types directory could pass).
4. `/usr/local/include`: the driver passes it to the front end as a system directory (`CERASTES_TOOL_*_SYS_INCLUDES` has it, `tool_paths.h:14-15`) and
   `system_directories` calls it a user directory (`verify_config.cpp:55`, "writable"). A header found there is flagged and verified. Empty on this host.
5. Any file of `<repo>/include` other than `cerastes.h` (flagged, verified by path: only that one file is a system file) and any file of `<vlibc>/include`
   outside `include/vlibc` and `<vlibc>/src` (flagged, not a library file). None exists today [R `ls -R include third_party/vlibc/include`]; a future
   file there is refused until it is classified: the fail-closed behaviour wanted.
6. A flag-3 linemarker or `#pragma GCC system_header` in a verified file: a record with `full_name == NULL` (or, by `preproc.c:2589`, an overwrite of the
   current record's flag). The first is refused by `reject_line_directives_pass`; the pass of this design skips `full_name == NULL` records (it only reads
   physical records) and is a second net for the overwrite.

The reverse disagreement (path says system, front end says not: `#include "/usr/include/string.h"`, tests `tests/annotations/negative/
macro_channel_abs_path_*.c`, `pp_system_abs_path.c`) is unchanged and not the finding: the front end is stricter than cerastes there.

### 1.5 An EDG change?

No. Everything is read from the IL (`from_system_include_dir`, `first_seq_number`, `full_name`, `first_child_file`, `next`) by walking the record tree,
as `annotation_checks.cpp:collect_own_files` (:2018) and `reject_line_directives_pass` already do. No configuration macro either.

## 2. Where the check goes, how it reports

### 2.1 Place

`back_end()` (`src/backend/back_end.cpp`), before `check_annotations()`:

```cpp
    if (cerastes::verify_config().on && cerastes::report_program_files_read_as_system())
    {
        cerastes::flush_diagnostics();
        return;
    }
    cerastes::check_annotations();
```
Why first, not in `verify_encode()`: (1) `verify_encode` is reached only when `check_annotations` reported nothing (back_end.cpp:44), so a
check there would be hidden by any annotation finding in the relaxed file, and the annotation checks (the preprocessor scan, `check_macros_in_il`) read
that file's text as the program's own; (2) it must not rely on the macro channel's gate, which is the last step of `verify_encode` and reports only when
nothing else did (session 3); this pass is the first gate, before anything reads a position; (3) one cause, one error: the refused program gets the
new error alone, so the tests' `expect:` lines name one error. It is also the only place that runs before the annotation walk, which in a verify run
treats a flagged verified file as an own file (`own_source_file`, annotation_checks.cpp:1989). `--cerastes_walk` and the walker never
call it (`verify_config().on` false). The driver needs no change: the errors are counted by `flush_diagnostics`, `front_end_exit_status` gives 2,
Silicon is not started (same path as every other back-end rejection) [R back_end.cpp:19-51; verify_main.cpp after `edg_main`].

### 2.2 The decision, as a pure function (unit-testable without a front end)

In `verify_config.{h,cpp}`:

```cpp
// Question 628: a file the front end read as a system file (EDG's flag) that cerastes nevertheless verifies as the program's own: by canonical
// path neither a system file nor a library file (0046 item 3) nor one of vlibc's source files (0075 item 15).  A path that cannot be resolved is one (fail closed).
bool is_program_file_by_path(const std::vector<std::string>& system_dirs, const std::string& cerastes_header,
                             const std::vector<std::string>& library_dirs,
                             const std::vector<std::string>& vlibc_source_dirs, const std::string& path);
```
= `!is_system_file(system_dirs, cerastes_header, path, library_dirs) && !is_library_file(library_dirs, path) && !is_vlibc_source_file(vlibc_source_dirs, path)`.
(`is_system_file` is already false for a library file, so the middle term only matters for readers; keep it explicit.) A non-existent path: `is_system_file`
false (it cannot be canonicalized), `is_library_file` false, `is_vlibc_source_file` false: the function is true, the file is refused. `cerastes --selftest`
(`src/driver/selftest.cpp`) gains about 12 checks on it: a user path under `<repo>/include/../tests` (true), `include/cerastes.h` (false), a platform
path (false), a library path (false), a vlibc source path (false), a user path under `/usr/local/include` (true), a directory equal to a user `-I` that
is a system directory (true), a missing file (true), `<vlibc>/src/..` spelled `include/../src` (false: canonical), a lookalike `<vlibc>/src2/x.c` (true).

### 2.3 The walk (`src/backend/system_read.{h,cpp}`, new; a unit in `src/backend/CMakeLists`)

```cpp
bool report_program_files_read_as_system();   // true when it reported (or found an internal inconsistency)
```
Iterative DFS over `il_header.primary_source_file`'s tree (explicit stack, no depth cap needed; a visited-set guard turns a repeated node into
`internal_inconsistency` + `verify_config().out.internal_inconsistency = true`, as the macro channel does for a bad tree). Frame = {record, anchor, top,
covered}: `anchor` = nearest ancestor record that is a placed (`full_name != NULL`) record without the flag (the primary file, a quoted program header
...); `top` = the first flagged record under `anchor` on the path (the `#include` the user wrote); `covered` = an ancestor was already reported.
For a record `f` (children in `next` order, so the order is the include order and deterministic):
- `placed = f->full_name != nullptr`; a `full_name == NULL` record (`#line`, pragma) is transparent: its children keep `anchor`/`top`/`covered`; it is
  refused elsewhere (`reject_line_directives_pass`).
- `flagged = placed && f->from_system_include_dir`.
- `relaxed = flagged && is_program_file_by_path(cfg.system_dirs, cfg.cerastes_header, cfg.library_dirs, cfg.vlibc_source_dirs, f->full_name)`.
- if `relaxed && !covered`: report once (2.4); then the children are `covered`.
- the children of a placed unflagged `f` get `anchor = f`, `top = null`; of a flagged `f`, `anchor` as before and `top = top ? top : f`.
A flagged file that is exempt (vlibc source, library, system) does not cover its children: a program file that `vlibc`'s source includes is refused
(reported at the program's `#include` of that source, naming the file). The primary file is checked for the flag too (never true; if it is, one report with no position).
**Once per `#include` line**: one report per relaxed record that has no relaxed ancestor, so a header included twice by the `<..>` route gives two
errors (two lines to repair), a nested relaxed header gives none of its own (its ancestor's), and the same canonical file reached by two lines is two
reports (a guarded second inclusion is still a record the front end flagged, and which inclusion read the text is not recorded; deliberately
conservative).

### 2.4 Position and message

The position is the include line of `top` (the user's own `#include`): `seq = top->first_seq_number - 1`, valid when `top->first_seq_number > 1` and
`physical_file(seq) == anchor` (conv_seq_to_physical_file_and_line); reported with `report(Diag::program_file_read_as_system, a_source_position{seq, column 1,
orig_seq 0}, {name})`, which prints through the existing machinery (`diag_position`: file name, line, source line, caret at column 1; in the
primary file for the tests). If the check fails (a zero-line file, a position that does not resolve): `seq = f->first_seq_number`, if `physical_file` of
it is `f`, else `report_at` with an empty `DiagPos` (no position; the briefing's "or the first position in it"). `name` = `f->file_name` (the display
name as the front end writes it, `include/../...` spelling and all, as the macro channel's message names its file).

New `diagnostics.def` entry (the tag is new: a `diagnostics.def` line, the page lines of section 4's doc item, and the rejected tests of section 4):

```
CERASTES_DIAG(program_file_read_as_system, error,
              "\"%s\" is a file of the program, which cerastes verifies, but the front end read it as a system file, because it was found "
              "through a system include directory or included by a system file: the front end drops its own warnings and softens its errors "
              "in a system file, so constructs that cerastes refuses everywhere else (an excess initializer, a multi-character constant, a "
              "string too long for its array, a \"register\" array) would reach the checks unseen; include it with quotes, or through a "
              "directory given with -I that is not a system directory (decision 0011 item 4)")
```
(The record may reword it; keep the two facts and the repair. `-I` of a system directory does not help: say so in the docs page, not the
message.) The tag is not an existing one: `program_macro_in_system_file` names a macro, `system_header_pragma_in_verify` and `line_directive_in_verify` a
directive in a file already verified; none says "route". The first argument is the only `%s`.

### 2.5 Files and size

| file | change |
|---|---|
| `src/backend/system_read.h`, `.cpp` (new) | the walk, ~110 lines |
| `src/backend/verify_config.{h,cpp}` | `is_program_file_by_path`, ~15 lines |
| `src/backend/back_end.cpp` | the call, 5 lines, one `#include` |
| `src/backend/diagnostics.def` | the entry above |
| `src/backend/CMakeLists.txt` (or `src/CMakeLists`) | one source |
| `src/driver/selftest.cpp` | ~12 checks (selftest count 277 to about 289) |
| `internal/encoding.md`, `internal/il-inventory.md` | the rule and the table of 1.3 |

About 150 added lines in total; no existing line of `encode.cpp`, `il_query.cpp`, the walker or the driver changes; `scripts/format.sh` applies.
Every program's Viper and map are untouched (the pass runs before the encoder, adds only a refusal, and a unit with no flagged-and-verified record
returns false without reading anything else).

## 3. The survey (3 of the briefing)

Static [R]: `grep -rn '#include *<\.\./\|<\./' tests doc scripts include third_party/vlibc`: only `<../src/string.c>` / `<../src/alloc_glue.h>`
(vlibc's sources, exempt) in `tests/vlibc/string_src.c`, `tests/vlibc/negative/string_macro_while_src.c`,
`string_src_macro_glue_inject_right_strlen.c`, `string_src_macro_glue_inject_wrong_memcmp_helpers_true.c`, and `scripts/test_run_tests.py`
(test sources in strings). Every other angle include in `tests/` and `doc/` is a bare system, library or cerastes name (`<stdlib.h>`,
`<vlibc/string.h>`, `<sys/wait.h>`, `<sys/cdefs.h>`, `<cerastes.h>`); every user header is included by quotes (`"../headers/x.h"`, `"headers/x.h"`).
No `// verify-options:` carries `-I` or `--sys_include` (`VERIFY_OPTIONS_ALLOWED` allows `--strict-init`, `--strict-owner` and the vlibc fixture
option only). The harness's native compile uses `-I <include> -I <vlibc include>` (run_tests.py:2192) for the tests that are also compiled by clang and
gcc: not the verifier's command line. Absolute quoted paths (`#include "/usr/include/string.h"`, three tests) are the unflagged direction.

Dynamic [R]: `survey.py` (the same decision as 2.2/2.3 on `--il_display` of every source, with `frozen/s3end` and the driver's command line, vlibc
directories as `--sys_include`) over `tests` and `doc/modules/ROOT/examples`: **8735 sources (.c in C23, .cpp in C++20): 0 records flagged and
verified-by-path and not exempt**; 240 of them produce no IL listing (the front end reports an error first, so `back_end()` never runs: the new pass
cannot change their verdict). The `.c` tests that also run in C++20 (6821 files with `// mode: ... c++20`) were surveyed again in C++20 (`FORCE_CPP=1`): **6821 sources, 0 such records**, 72 with no IL listing (a front-end error first).
The survey flags the three probes it should (`p1/main.c`, `p2/sys_1162.c`, `p4/main.c(pp)`), so it does see the class [R `survey-probe.txt`].
Not covered by it: platform-specific trees (macOS, section 5), and `tests/long` cases beyond the sources it walked (it walks every `.c`/`.cpp` under `tests/`,
`tests/long` included).

Result: no existing test or doc example changes verdict, and no `expect:` line moves. If the implementer's full regeneration (acceptance, 6) differs from
`frozen/s3end`'s `vpr`/`map` in any file, that is a STOP.

## 4. Tests (the test-mutator writes them; the doc owner writes the page)

Headers live in `tests/scalar/headers/` (the existing home of `clamp0.h` and `line_directive.h`); each test reaches its header by
`#include <../tests/scalar/headers/sysroute_<x>.h>` (the include directory `<repo>/include` is the driver's `--sys_include` in both modes and on both
platforms; `..` leaves it for the repository, the same spelling as `<../src/string.c>` leaves vlibc's). Tests in `tests/scalar/negative/`.
`E` = `// expect: rejected cerastes-program_file_read_as_system @ L<n>` at the `#include` line.

| test (mode) | content | expect |
|---|---|---|
| `sysroute_free.c` (c23, c++20) | a construct-free function in the header | E; twin `sysroute_free_quoted.c` (same header by quotes) **verified** native-ok (the rule is the route) |
| `sysroute_excess_init.c` (c23; c-only: C++ has #146 for both routes) | `int a[3] = {1,2,3,4};` | E; quoted twin: `excess_initializers_ignored` at the header's line |
| `sysroute_string_too_long.c` (c23) | `char t[2] = "abc";` | E; quoted twin: `excess_characters_in_literal_ignored` |
| `sysroute_multichar.c` (c23, c++20) | `int m = 'ab';` | E in both; quoted twin: `multi_char_literal` |
| `sysroute_register_array.c` (c23) | `register int r[3]; r[0] = 0;` | E; quoted twin: `address_of_register_variable` |
| `sysroute_nested.c` (c23, c++20) | route header that includes `"w.h"` with the multichar | exactly one E (the nested file is covered); a quoted nested twin verifies/fails as the front end says |
| `sysroute_twice.c` (c23) | the route header included twice (guarded) | two E at the two lines |
| `sysroute_vlibc_exempt` = existing `tests/vlibc/string_src.c` (c23) | unchanged | verified (must keep) |
| existing `tests/vlibc/negative/string_src_*.c`, `string_macro_while_src.c` | unchanged | their own expects |
| a real system header route | every existing test with `<stdlib.h>`, `<string.h>`, `<cerastes.h>`, `<vlibc/string.h>` | unchanged |
| `library_fixture` tests (0046 item 10) | unchanged | unchanged (fixture dir is a library dir) |
| `scripts/test_run_tests.py` unittest (harness python test, needs a binary) | `cerastes verify <p.c> -I<dir of <stddef.h>>`, dir read from `cerastes --cerastes_print_edg_command c23` | the new error at the include line (the `-I`-of-a-system-directory route, which `VERIFY_OPTIONS_ALLOWED` cannot carry) |

Mutants the set must kill (for `scripts/mutate.py` / the reviewer): dropping the flag test (then `sysroute_free_quoted.c` is refused: its twin must verify),
dropping the library exemption (every `<string.h>` test fails), dropping the vlibc-source exemption (`string_src.c`), dropping `covered` (`sysroute_nested`
reports twice), anchoring at the immediate parent (`sysroute_nested` reports at a header line, not the primary's), reporting only the first file
(`sysroute_twice`), skipping the C++ run (the `.c` files run in both).
Doc: `verifying.adoc` "What is verified" gets a paragraph and an example (`doc/modules/ROOT/examples/verifying/system_route_rejected.c`, header next to it,
reached by `<../doc/modules/ROOT/examples/verifying/...>`), `error-messages.adoc` a line for `cerastes-program_file_read_as_system`.

## 5. macOS (for the handoff's CI list)

Same code and same rule; what differs is the data. [I; nothing here ran on macOS]
- `CERASTES_TOOL_*_SYS_INCLUDES` are the SDK's and the CLT's directories scraped at configure time (`<sdk>/usr/include`, libc++ `usr/include/c++/v1`, the
  clang resource directory; no `-isysroot`, the driver passes none to the front end). A platform header is refused by the new pass only if its canonical
  path leaves every one of those directories (a symlink out of the SDK); this host has no such link (`find <dir> -type l` over the four directories resolves inside
  them; the `/usr/include/clang/<n>/include` links point into other LLVM versions that no run reaches). Today such a header would already
  be verified as the program's and, in the SDK's headers, fail the encoder: the CI's full run is the check.
- `/usr/local/include` is a user directory for the path rule and a system directory for the front end on both platforms; on Intel Homebrew it holds
  headers, on Apple silicon (`/opt/homebrew`) and in CI it is empty. A program that includes from it is newly refused (question 1).
- The new tests use repo-relative `<../tests/...>` from `<repo>/include`: no SDK path, no `/tmp` (macOS's `/tmp` and `/var` are symlinks, so a test in
  `/tmp` would canonicalize differently; the repository is not). The harness's `same_file` handles the relative name against the front end's
  `include/../tests/...` absolute spelling only for an `@ <header>` expectation; these tests expect the error in the test file, so it is not used.
- The Linux-only `macro_channel_abs_path_*` tests are about the unflagged direction and stay `Linux only`.

## 6. Cost, risk and acceptance

- `src` diff: about 150 lines (2.5). No change to the encoder, the walker, VIR, Viper, or any position map. No EDG change, no pin move, no new
  configuration macro.
- Programs that change: any program whose include tree has a flagged, path-verified, non-exempt record: none in the tests or doc (3); real programs that
  include from `/usr/local/include` or through `-I<system dir>` (questions 1, 2); a program whose header was reached by `<..>` through a system directory.
  All were verified under the front end's relaxations; all become refusals with a message that names the repair (quotes, or an absolute quoted path).
- Soundness reading: the rule is a refusal on two positively read facts per record (the flag; the path classification) and never accepts anything
  new; an unreadable path (`full_name` set but not resolvable) is refused (verified by `seq_in_verified_file`'s own convention); a record with no
  `full_name` is not read (refused elsewhere). A file that is both flagged and exempt keeps its previous status (the vlibc exemption stands on
  `scripts/check_vlibc_headers.sh`, which compiles every `*.c` under `<vlibc>/src` as an ordinary file with no diagnostic allowed; note that a
  `*.h` under `src/` that no `.c` includes is compiled by nothing, an existing gap of record 0075 item 15, not made worse here).
- Acceptance for the implementer: (1) `scripts/format.sh --check`; (2) `cerastes --selftest` passes with the new checks; (3) regenerate the whole
  corpus with the hook (`scripts/regen_vpr.py --out <new dir>`) and `scripts/vprdiff.py` against the s3end/V2-commit tree: 0 differences (11336 files
  expected); (4) the new tests, then the vlibc, annotations and scalar areas; (5) `scripts/check_vlibc_headers.sh`; (6) `python3 scripts/test_run_tests.py`.

## 7. Questions for the orchestrator

1. **`/usr/local/include` and `-I<system directory>` (routes 3 and 4): refuse, or make the two views agree?** (a) Refuse (this design; fail closed, one rule, a
   user whose header lives in `/usr/local/include` writes `#include "/usr/local/include/x.h"` or copies it, because a quoted absolute path from an
   unflagged file is not flagged: `il_def.h:218-225`). (b) Additionally move `/usr/local/include` in the driver from `--sys_include=` to a plain `-I` at
   the same place in the list (EDG keeps the command-line order: `p3/il_b2.txt` shows `-I` first wins and `uinc` last loses), so the front end treats the
   directory as the program's, like the path rule: then headers there are checked with the front end's errors and the new rule never fires on them. (b) is
   not sound by itself (it needs this pass for the other routes) and changes the command line of every run (a probe of 8000 files for identical Viper,
   about 10 minutes). Recommendation: (a) in this commit, (b) offered to the owner as a follow-up (a user-facing capability, not a soundness matter).
2. **One error per include line or per file?** Chosen: per include line, no report for a descendant of a reported record (so the user fixes every
   line that must change and nothing is reported twice). The alternative (per canonical file) hides a second include line behind the first. Say if the
   record wants the other.
3. **Early end of the run** (no annotation checks, no encoder after a report). Chosen. The alternative (report and go on, as `reject_line_directives_pass` does)
   lets annotation errors in the relaxed file print beside the new one.
4. The record text of the exemption (library files and vlibc's own sources, by path; nothing else) is yours; section 0 explains why the briefing's
   "vlibc's own source files only" cannot stand.
