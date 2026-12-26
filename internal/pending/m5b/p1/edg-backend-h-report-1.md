# edg-backend-H, report 1: Queue 1 (the two fixes on Commit 1), 2026-12-26 15:58Z

`W` = the m5b worktree. [R] = run or read here, [I] inferred. `counsel`: 0 of 3. Silicon: `run_tests.py -j 2` once. No commit.

## Outcome
Both fixes are in, separately visible in `edg-backend-h/fixes-queue1.diff` (against the snapshot `e97f5cda04`; two files: `pp_events.cpp` = F1, `annotation_checks.cpp` = finding 2). Built with no warning.
No refusal moved. `format.sh --check` 173 conform; `cerastes --selftest` 1288 pass; kept `.vpr` and `.map` of ten verified files and the walker listing of three golden files byte-identical to `frozen/c1a` (`edg-backend-h/same.sh`) [R].
`run_tests.py` on `tests/scalar/negative/attr_*`, `attr_allowed_ok{,_cpp}`, `attribute_dropped_rejected.c`: 40 passed, 0 failed [R]. Not run: full suite, `run_selftests.py`, rejection corpus.

## 1. F1, the tag
Cause [R]: `attribute_is_supported("cold", "gnu", af_std)` is FALSE. The front end reads `[[gnu::x]]` (and in Clang mode `[[clang::x]]`) as `__attribute__((x))`
(`attribute.c`, `get_attr_descr_for_attribute`), and `attribute_is_supported` does not repeat that mapping. `known_to_front_end` now asks as that function does.
For `clang::` with Clang >= 21 it also asks for the GNU name without a namespace (`attribute_namespace_satisfied`), so `[[clang::noinline]]` in a dropped position gets the tag it already gets on a function.
Probe, on `static_assert` in C23 [R]: `gnu::constructor`, `gnu::cold`, `gnu::aligned(16)`, `__gnu__::__cold__`, `clang::noinline` -> `unsupported_attribute`;
`gnu::nosuch`, `clang::nosuch`, `nosuch::a`, `cold` -> `unrecognized_attribute`. Only the tag of the message can differ.

## 2. Finding 2, the lambda signature check
The hook now reads the first parameter type that the signature check meets as `error_type()`, inside the loop, so `is_error_type` is what detects it. Flag `g_signature_injected`, once a run. The function comment now calls the check a second net.

**For test-mutator** (tried in a private copy: `ChecksSelftestTests PrinterPathTests EventsReaderTests` 21 OK, copy removed [R]):
- In `ChecksSelftestTests.SOURCE`, between `count` and `use`, a non-template function (it must be after the first two, so that the two node hooks and the first-tree hook do not move; no folded constant in the lambda):
  `"int above(int n) CERASTES_REQUIRES(cerastes::forall([](int i, int m) "` `"{ return i < m || i >= m; }, n))\n{\n  return n;\n}\n\n"`
  and `use` returns `twice(1) + count(1, 2, 3) + above(1);`.
- Without the option: still exit 0, no output. With it: one more error, at that function's line (15), col. 53 (the lambda's `[`):
  `error #cerastes-annotation_substitution_error: an annotation argument is erroneous after template substitution (error type)`
  The first two stay on line 4 (`(error expression)`, `(error type)`); 10 errors in all.
- `tags.count("cerastes-annotation_substitution_error")`: 2 -> 3; the line check I used: `[4, 4, 15]`.
- Texts to bring up: the comment above that count, `tests/README.md` about L564-577.
- **F1 line** (optional, yours): in a test with dropped attributes, `[[gnu::constructor]] static_assert(1);` is `unsupported_attribute` and `[[gnu::nosuch]] static_assert(1);` is `unrecognized_attribute` (C23).
- To run `cerastes-fe.sh` tests before Commit 1 I used a copy of `scripts/` with its own `build/env.sh`, `CERASTES_EDG_SRC_ACTIVE=W/third_party/edg`, as you did.

## Seen, not changed
`struct A { int x; } __attribute__((constructor));` (C23) is `unrecognized_attribute` from the encoder's held-attribute gate, not from the event reader: the front end drops the kind after `#1835` [I for the reason].
Refused either way; not part of F1.

## Addendum: the four guards (plan §2 F item 2) and the switches, 15:59Z

**Guards.** `src/backend/register_attributes.cpp`: four `#error` guards with one line of reason each, behind the three that stood there (the briefing said two): `EDG_PREPROCESSING_EVENTS`
(with `#include "macro.h"`), `EDG_FIRST_DECLARATION_ATTRIBUTES`, `EDG_TYPEDEF_REDECLARATION_ATTRIBUTES`, `EDG_INCOMPLETE_PLACE_OPERAND_ATTRIBUTES`. No flag set. Diff: `edg-backend-h/guards.diff`.
`pp_events.cpp` keeps its own `#error` for the first. Built at the tip with no warning; `format.sh --check` 173 conform [R].
**Each fires** [R]: the file compiled `-fsyntax-only` with the old pin's command (`build/cmake/compile_commands.json`, headers `third_party/edg` at `c8a18a5c47`): four errors and no other
(`edg-backend-h/guards-oldpin.txt`): register_attributes.cpp:55 `... (EDG_PREPROCESSING_EVENTS) ...`, :62 `(EDG_FIRST_DECLARATION_ATTRIBUTES)`, :69 `(EDG_TYPEDEF_REDECLARATION_ATTRIBUTES)`,
:76 `(EDG_INCOMPLETE_PLACE_OPERAND_ATTRIBUTES)`, each "cerastes M5b needs the EDG fork's ...: pin the fork series (decision ...)".

**Switches: no finding** (by reading, no verifier run). Enumerations with new values [R `il_def.h` diff]: `a_statement_kind`, `an_il_entry_kind`, `a_pragma_kind`, `a_gcc_pragma_kind`, `a_typeref_kind`,
`a_special_function_kind`. Switches of `src/backend` and `src/driver` whose labels name one (`edg-backend-h/switches.py`): ten, none on the pragma, typeref or special-function kinds.

| Switch | `default` |
|---|---|
| `annotation_checks.cpp:4550` `ghost_ancestor_ok` | `return false` |
| `encode.cpp:15401` pure body reader | refuses (`pure_function`) |
| `encode.cpp:40608` `lemma_kind_text` | a text, used in a refusal |
| `encode.cpp:41175`, `:41493` lemma body reader and walk | `refuse_lemma`, `lemma_walk_fail` |
| `encode.cpp:48133` statement encoder | `rejected_statement` |
| `encode.cpp:50346` `dangling_else` walk | `return` (stops looking); the statement itself then meets `:48133` |
| `encode.cpp:22840` `mention_entry`, `il_query.cpp:219` `collect_entry`, `walker.cpp:151` | `break`: collectors, they accept nothing |

The three collectors miss nothing by skipping `iek_expansion_stmt_info`: EDG's walker visits its statements, variable, scopes and expressions as entries of their own [R `walk_entry.h:2102`], and the entry has no `attributes` field [R].
By the way (if-chains, read only where they name one of these enumerations): each `sfk_` and `trk_` test I read either names what it accepts or leads to a refusal; the three new typeref kinds are lexical
(`il_def.h:9780`: the underlying type is the real one). The 55 `stmk_` comparisons were not read one by one.

## Addendum 2: Audit G's three should-fix items, 16:12Z

Diff against my state before it: `edg-backend-h/fixes-g.diff` (ten files of `src`). Built in `build/` (pinned submodule at the tip, under the build lock; `build/override` is gone), no warning; `format.sh --check` 173 conform; `cerastes --selftest` 1291 checks pass (1288 + 3) [R].
`run_tests.py -j 2` over every `*pragma*` test of `tests/scalar`, the two doc examples and `tests/memory/negative/pragma_system_diag_pragma.c`: 90 passed, 0 failed [R]. Not run: full suite, `run_selftests.py`, the `.vpr` comparison (no encoder output path changed [I]).

1. **The gate reads no file.** `UnlistedPragma` carries the text the scan read (`shared_ptr<const std::string> scanned`); `live_unlisted_pragmas` compares the listing's lines with that; `read_whole` is gone (`stat` for identity stays). No text: refused.
   Judging is per entry and only the report is deduplicated by line, so a second name whose scanned text differs cannot hide behind the first. Three unit checks in `selftest.cpp`. Still open, as the audit says: a change in *another* file (a macro's value). Not reproduced as a timed run.
2. **Item 5's text.** The message is `%s: cerastes relies on the front end's errors, ...`. Verified file: unchanged. System file, at the `#include`: "a header that this `#include` reaches holds a diagnostic pragma: cerastes relies on ..." [R]. No `#include` found (not expected to be reachable): "a system header holds a diagnostic pragma". The tag is unchanged.
3. **Hook `listing_failure`**: the second listing run gets a listing path in a directory that does not exist, so the real failure path runs. A run with it never ends `verified` (as every hook).
   **For test-mutator** (checked by hand in `build/cerastes` [R]), program (C23; a skipped unlisted pragma, so that the listing runs happen):
```c
#include <cerastes.h>
#if 0
#pragma GCC ivdep
#endif

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
```
   Without the option: `<file>: verified (1 function; ...)`, exit 0. With `--cerastes_verify_selftest=listing_failure`: exit 3, stderr
   `cerastes: error: the preprocessor failed to list the lines it reads (the program was not checked)`.
   Record 0011 item 13 lists the hooks in prose; the line for this one is the orchestrator's.

## Addendum 3, 16:24Z

Re-read R1: the comment on `UnlistedPragma` (`verify_config.h`) now says what the carried text closes (scan to listing runs) and what it does not, and names record 0017's "Not closed". Comment only; `format.sh --check` conform, `build/` builds [R].

## Addendum 4: Audit V's should-fix 2 and note 9, 16:32Z

Diff: `edg-backend-h/fixes-v.diff` (`pp_events.cpp`, `diagnostics.{h,cpp}`, `verify_main.cpp`). `build/` at the pin, no warning; `format.sh --check` 173 conform; `cerastes --selftest` 1291 pass; `EventsReaderTests` 9 OK; `run_tests.py` on `pp_event_*` 6 passed [R].

### Note 9, `pack` in a system header under a program macro: **every form is refused; nothing verifies wrongly** [R]
Temporary `system_fixture` headers (removed): `pack(push, 1)`, `struct sysfix_in {char a; int b;}`, the pop (`#pragma pack(pop)`; `_Pragma("pack(pop)")`; both ends `_Pragma`), `struct sysfix_after {char a; int b;}`; the program asserts `sizeof(struct sysfix_after) == 8`, C23 and C++20.

| Program | gcc 16 | clang 21 (as the front end) | cerastes, all three headers, both modes |
|---|---|---|---|
| `#define pop push`, `#define push pop`, `-Dpop=push`, `-Dpush=pop` | 8 | 5 | `program_macro_in_system_file` |
| `#define pop`, `-Dpop=` | 8 | 8 | `program_macro_in_system_file` |
| `#define pack once`, `-Dpack=once` | 5, 8 | 5, 8 | verified with 5 and 8: nobody expands the pragma's name |
| `#define push`, `push x y` | (in: 5) | (in: 8; `x y` fails) | the front end's errors #661, #14 |
| `#define push 1 2`, `push 4`, `push 0` | (in: 5) | (in: 8; `1 2` fails) | `program_macro_in_system_file` |

With a structure of the verified file declared after the include (`{int b; char a;}` too), the refusal that comes first is `unsupported_declaration` (packed layout).
For test-mutator, if wanted as a pin: header `#pragma pack(push, 1)` / a structure / `#pragma pack(pop)` / a second structure; program `#define pop push` before the include: `rejected cerastes-program_macro_in_system_file`.

### Should-fix 2: two hooks (record 0011 item 13: neither ends `verified`; a run that nothing refuses exits 3)
- `drop_pp_scan`: the scan's `preprocessor_state_change` and `preprocessor_scan_incomplete` are not recorded; the gate then reports.
- `refuse_pp_events`: the same, **and** every operator event is judged as the program's own (a system file's too), **and** one event without a position is added. Needed because, by reading, no program reaches the `#include` or the no-position placement: an event all in system files is accepted, and any program part of one is refused earlier (`program_macro_in_system_file`).

**Programs and outputs** (checked in C23 and C++20 with `--cerastes_verify_selftest=system_fixture` beside the hook; every report is tag `cerastes-preprocessor_state_change`; the message begins with the text quoted and goes on "changes the state of the preprocessor when it is expanded, ..."):
```c
#include <cerastes.h>
#include <sysfix_pragma_operand.h>
#define QUIET _Pragma("GCC diagnostic push")
QUIET
_Pragma("GCC diagnostic pop")

int f(int x)
    CERASTES_REQUIRES(x >= __COUNTER__)
{
  return x;
}
```
| Hook | Exit | Reports, in order |
|---|---|---|
| none | 2 | the scan's: line 3 `"_Pragma"`, line 5 `"_Pragma"`, line 8 `"__COUNTER__"` |
| `drop_pp_scan` | 2 | line 4 `the macro "QUIET" (its expansion uses _Pragma)`; line 5 `"_Pragma"`; line 8 `"__COUNTER__" inside an annotation` |
| `refuse_pp_events` | 2 | no file and no line: `"__COUNTER__"`; line 2 `the macro "SF_IGNORED" (its expansion uses _Pragma)` (at the `#include`); then the three of `drop_pp_scan`; "5 errors detected" |

So one run of `refuse_pp_events` has all three placements and both texts. A second program pins the acceptance beside them: `#include <cerastes.h>`, `#include <sysfix_pragma_operand.h>`, `int f(void) CERASTES_ENSURES(r, r == 1) { return 1; }`: no hook, verified; `drop_pp_scan`, exit 3 `cerastes: error: self-test hook drop_pp_scan was active and the program still verified`.
The no-position line is printed as `error #cerastes-preprocessor_state_change: "__COUNTER__" ...` (no `"file", line N:` before it).

### The clause `!platform_position(m.position)`
**No program reaches it alone** [I, with a probe]. An invocation inside system text has its name's place in the program only when the name was written in the program, which means in the replacement list of a program macro (or a `-D` one); that macro is then a member of the same chain, refused by its definition. Probe (`list_events`; `#define pop SF_COUNT`, system text using `pop` directly, as an argument and by pasting): member `SF_COUNT` is "written at" the program, and member `pop` is defined there, every time. The one macro the fork leaves out of a chain (between a function-like name and its `(`) is in no chain, so the clause does not see it either.
So a mutant of that clause survives every test. I left it: the filed rule asks for every position, and it is what holds if a later fork drops a member from a chain.

## Addendum 5: the empty chain (counsel report 3, question 5) and R2's comments, 16:45Z

Diff: `edg-backend-h/fixes-c.diff` (`pp_events.cpp`, `diagnostics.h`, `verify_main.cpp`). `build/` under the lock, no warning.
1. `accepted_pp_event` accepts only a non-empty chain with every position in a system file; the comment says why. **The message was changed for this case:** the subject is `"_Pragma" outside every macro in a system header` (before: `"_Pragma"`, which at an `#include` line did not say where the operator is). Only for an empty chain whose own position is all system; a verified file's operator keeps its text.
   Probes (temporary headers, removed) [R]: `_Pragma("GCC diagnostic push")` outside every macro, and a header ending in a bare `_Pragma` with the program's `("GCC diagnostic push")` behind the `#include`: both refused at the `#include`, C23 and C++20.
2. Comments: the three hooks are in `verify_main.cpp`'s list; `diagnostics.h` and `pp_events.cpp` say that `report_evaluated_otherwise`'s `preprocessor_scan_incomplete` is dropped too.

Checks [R]: `format.sh --check` 173 conform; `cerastes --selftest` 1291 pass; kept `.vpr` and map of 20 verified files that include libc++ headers byte-identical to `frozen/c1c`; `run_tests.py` on the operator tests (`pp_event_*`, `memory/negative/{pragma_operator*,system_pragma_*}`): 30 passed, 0 failed.
`EventsReaderTests` + `EventsReportingHookTests`: 13 of 14; the one failure is `..._has_an_empty_chain_and_is_refused`, which expects the old subject (`scripts/test_run_tests.py:20274`, test-mutator-2's).
