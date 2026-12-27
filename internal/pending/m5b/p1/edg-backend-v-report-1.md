# edg-backend-V, report 1: the reader of the fork's events (Part V, my half), 2026-12-26

[R] = run or read in this session; [I] = inferred. `counsel`: 0 of 3 calls. Silicon: one run at a time. No commit, no `git add` beyond `-N`.

## Built
- `src/backend/pp_events.{h,cpp}` (new), `back_end.cpp` (+ the read), `src/backend/CMakeLists.txt` (+ `pp_events.cpp`). `macro_channel.{h,cpp}` unchanged (not needed).
- Interface with edg-backend-G (both sides in the tree, [R] built and run): `request_front_end_events()` (G calls it in `verify_main.cpp` and `main.cpp`),
  `report_preprocessing_events()` and `report_unaccounted_attributes()` (G calls them in `verify_encode` after `report_evaluated_otherwise()`), hooks
  `list_events` and `unknown_event` (G added them to `is_hook`). G's `accepted_attributes.h` is what the reader uses.

## What each rule reads
- **Read** (`back_end()`, verify mode, every run, after the program-file-read-as-system check, before anything is judged): `first_preprocessing_event()`.
  Not requested: EDG's internal error (exit 3). A kind outside the four: internal error that names the number (exit 3). Gates called without the read: internal error.
- **`__COUNTER__` / `_Pragma` / `__pragma`** (rule 2): accepted only if every position is in a system file that is neither `<cerastes.h>` nor vlibc's: the event's
  `seq` and `orig_seq`, and for each chain member both places of `position` and of `definition_position`. Asked positively: seq 0, predefined, command line,
  unplaceable (classed verified) are the program's. An empty chain at a system position is accepted (the record requires only the positions).
  Tag `preprocessor_state_change`, today's message, subject: `"_Pragma" inside an annotation` when a macro defined in `<cerastes.h>` is in the chain; else
  `the macro "M" (its expansion uses _Pragma)` for the outermost chain macro; else `"__COUNTER__"` / `"_Pragma"` / `"__pragma"`.
  Place: first position in a verified file, outermost first (event, chain invocations, token, definitions); else the `#include` of a verified file that
  reaches it; else no position.
- **Attributes** (0011 amendment): skipped only if `seq` and `orig_seq` are both in a system file (here "system file" includes `<cerastes.h>`, as rule 3 says
  "a system file"; a cerastes macro used in the program has its `seq` in the program, so is judged). (a) `allowed_attribute_name`, namespace none or `gnu`.
  (b) an accepted entry with `seq != 0`, same family, namespace, name and four-part position, and no second attribute event of that name at that position.
  Else `unsupported_attribute`, or `unrecognized_attribute` when `attribute_is_supported()` says no (std/gnu/__declspec; alignas is always the former):
  `the attribute "[[ns::name]]" (an attribute that the front end drops here, or that cerastes does not read) ...`.
- **Last gate:** each gate returns without judging when `reported_count() != 0`; warnings are not counted ([R] `#warning` beside `[[omp::directive]];` still refused).
  Order: events, then attributes. One report per whole event position. Both stand before lowering and before the Viper.
- **`list_events`**: stderr, one line an event (`cerastes-event N: <op> at <place>, written at <place>: accepted | refused inside an annotation | refused as
  the program's own`), one per chain member with its class (verified file, <cerastes.h>, vlibc, system file, command line or predefined), one an attribute
  (`system file` / `allowed by name` / `judged: ...`; it does not say whether (b) then accepts). It prints whatever else is reported and filters nothing.

## Class table (chain member, by definition position)
| definition | class | event |
|---|---|---|
| in `<cerastes.h>` | `<cerastes.h>` | refused, inside an annotation |
| in a verified file | verified file | refused, the program's own |
| in vlibc (library or source file) | vlibc | refused |
| null (command line, predefined) | command line or predefined | refused |
| in a system file | system file | accepted only if every other position is system too |

## Checks [R]
- Build `build/override` against `m5b-fork` with `-Werror`: clean. `scripts/format.sh --check`: 173 files conform.
- Walker listing, 20 golden files, override `cerastes-fe` against the frozen tip `cerastes-fe` (include paths normalized): 0 differ. Not run through `run_tests.py`.
- `--keep-vpr` with `silicon_timeout`, 20 verified files against the frozen tip `cerastes`: `.vpr` and `.map` identical once `m5b-lane` in vlibc paths reads `m5b`.
- `list_events` over 40 C++ and 19 C system headers: 3,463 operator events, none refused; 43,619 attribute events, all `system file`. C headers: no operator event.
- `__glibc_macro_warning1(GCC ivdep)` (needs `#include <sys/cdefs.h>` first): `refused as the program's own`, chain of one system macro. [R] the scan refuses
  the name first; the gate's own text on it and on the other operator forms was seen by running the gates past other reports with a temporary switch, removed.
- `#include`-line placement: seen once the same way (libc++ events forced to refused): at the program's `#include`. Temporary switches all removed ([R] grep).
- Attributes: refused (2): file-scope `[[omp::directive]];`, class-scope `[[gnu::cold]];`, before `static_assert`, `using enum` (namespace and block), `extern "C"`,
  a tag without a declarator, cast, compound literal, `(void)`, `using` declaration and directive, namespace, `using T = int * alignas(16);` (also in a macro
  argument), `mode(__QI__)` under `sizeof`, `noreturn` on two declarators, a macro invoked twice inside another. Accepted (0): `unused`/`deprecated` in the
  dropped positions, `noreturn` on functions (C, C++, redeclared, `extern "C"`, namespace), `maybe_unused`, `likely`, 30-odd system headers.
- Probes of `internal/pending/m5b/s2/probes/` (9 sources, once): ppint four = EDG #3657; `p8.cpp` = `unrecognized_attribute`; `e4.cpp` = front end internal
  error, the same with the frozen tip; `rev1.c` with `-DEXPECT=5` = the scan's `preprocessor_state_change` @ L7 (event also classed refused), `=8` = #1574;
  `t_sp.c` not run usefully (needs its `sysprag.h`); `internal_CC_2719.c` stopped by me after 181 s CPU (known to reach the limit at pin and tip). Generators (.py) not run.
- vlibc `src/string.c` passes the front end and encoder; `alloc_core.c` and `alloc_glue_posix.c` are refused with the same errors as the frozen tip.
- Not run: `run_selftests.py`, any `run_tests.py`, the corpus regeneration and rejection proofs (E's), T-A and T-E over the corpus (il-analyst-2).

## What the reader cannot see
An expansion another compiler does and this reading does not (annotation between a macro name and `(`; `__VA_OPT__`): the two readings' comparison. A skipped
group. A macro between a function-like macro's name and its `(` (in no chain, the fork's exception). A program macro that only steers an `#if` of a system
header (in no chain). Three Microsoft-mode positions. An attribute in the front end's own text. Fail-closed side: a pasted token in a system header has
`orig_seq` 0 and would be refused (none in the headers above); an attribute scanned twice at one position (template, tentative parse) fails (b), not (a).

## For the orchestrator
1. No decision needed; nothing built differs from the filed text (the two readings of it are stated above: empty chain; `<cerastes.h>` in the attribute rule).
2. **test-mutator:** a golden test cannot name `list_events` (verify-options takes two hooks only), so "the must-fail of the reader alone" needs a self-test
   (`scripts/test_*.py`) that runs `verify --cerastes_verify_selftest=list_events` and matches the `refused as the program's own` line (exit 3).
3. `struct S { __attribute__((cold)) using enum E; ... };` at class scope is an internal error of the front end (`class_decl.c:34383`, frozen tip too):
   exit 3, fail closed; a `using enum` test goes at namespace or block scope. Possible EDG bug, not chased.
4. il-analyst-2 can use `list_events` for T-E; for T-A read the gate's refusals (`drops here` in the message), not the hook's `judged` lines.
