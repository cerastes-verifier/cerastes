# Audit V (Fable), 2026-12-26 15:40Z to 16:27Z: the reader of the front end's events

Snapshot `e97f5cda04`, frozen build `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/p1/frozen/c1a/`. `W` = the m5b worktree, `F` = `W/../m5b-fork`, `A` = `W/build/m5b/p1/auditor-v` (all probes and outputs). [R] = run or read here; [I] = inferred.

## Verdict

**Passed: no blocking finding.** I found no program that verifies wrongly, and nothing that needs a fork commit now. Two should-fix items, both about the second net for `__COUNTER__` and `_Pragma`: one is record text plus a test, the other is test infrastructure. The attribute gate held against every attack I made.

**My own mistake, disclosed:** one stock `tip-cpfe`/`pin-cpfe` run (16:18Z) had the worktree root as its working directory and wrote `W/e4.int.c`. I removed that one file after checking it named my probe path and was untracked. `git status` shows nothing of mine; no process of mine is left.

## Blocking

None.

## Should fix

1. **A pragma operator's chain does not cover its operand, so the reader accepts an event whose pragma text the program wrote. 0011 item 4's gate is what refuses it, not the events.**
   - *Fork:* `F/src/macro.c:6924-6930` records the event and its chain before `scan_pragma_operator` runs. That function (`macro.c:3381-3408`) fetches the `(`, the string and the `)` with macro expansion on. Macros expanded there are in no chain of that event. `ext_intf.rst`'s rule only covers "the token of the event, or a token of the text that led to it".
   - *Program [R]:* `A/e/p3.cpp` with `-Dignored=once` (also `A/e/p2.cpp`: `#define ignored once` before `#include <locale>`). libc++'s `_LIBCPP_CLANG_DIAGNOSTIC_IGNORED(str)` is `_Pragma(_LIBCPP_TOSTRING(clang diagnostic ignored str))` (`/usr/lib/llvm-21/include/c++/v1/__config:460`), invoked at `__type_traits/datasizeof.h:41`.
   - *What the hook prints:* `_Pragma at …datasizeof.h:41:1 [system], written at …__config:460:51 [system]: accepted`, chain = `_LIBCPP_CLANG_DIAGNOSTIC_IGNORED` only. The pragma that runs has the program's word in it.
   - *What saves it:* the run ends exit 2 through `program_macro_in_system_file` alone, which runs before the events gate (`src/backend/encode.cpp:53046`, events at `:53072`). Every form I built is refused there: a file macro, a `-D` macro, and a name a system macro forms by pasting (`A/e/p4.c`, `#define cosf cosf` before `<math.h>`). I could not build a harmful pragma text through this particular libc++ macro (its trailing string stays).
   - *What is untrue as filed:* `internal/decisions/0074-ghost-sequences-and-ghost-code.md:964` ("an event that the program's text had no part in"), `:961` and plan §2 V4 ("no paste, second lexing, `-D` macro or system header hides one"). `src/backend/pp_events.cpp:118-133` implements the record's words correctly.
   - *Fix, no fork commit:*
     - the record says the chain stops before the operand and that an accepted operator event leans on 0011 item 4, with that order of gates load-bearing;
     - a must-fail test of this form expecting `program_macro_in_system_file` (best as a `system_fixture` header, so it is not libc++-only), plus one `EventsReaderTests` case pinning the reader's `accepted` as the known limit;
     - owed to the next fork session: collect the operator's chain after its operand, or add the nodes whose argument parent is the operator's node.

2. **The reporting half of the events gate runs in no test.**
   - `report_preprocessing_events()` past its count check (`pp_events.cpp:475-484`), `report_pp_event`, the three placements of `report_event`, and `include_line_reaching` (`pp_events.cpp:189-284`) are reached by no test and by no program I could build.
   - The scan or an EDG error reports first in each of about 25 tries: splices, `%:%:` pastes, transitive system macros (`RES_AAONLY`, `_PSTL_PRAGMA`, pasted `_LIBCPP_DIAGNOSTIC_PUSH`); see `A/e`, `A/lx`.
   - `EventsReaderTests` (`scripts/test_run_tests.py:20167-20231`) pins `accepted_pp_event` only through the hook's listing. Deleting the call at `encode.cpp:53072`, or making `report_event` report nothing, passes every test. Invariant 2 holds for this rule only through the first net.
   - The clause `!platform_position(m.position)` (`pp_events.cpp:127`) is also killed by no test: in the advisor's F1 program the event's own `seq` already lies in the program.
   - *Options:* a fault-injecting hook that drops the scan's `preprocessor_state_change` report so one test reaches each placement (it never ends in `verified`); or the limit stated in the record with a home.

## Notes (each fails closed or is outside V's code)

3. **EDG crashes, stock `cpfe` at the tip and at the old pin [R].**
   - `_Noreturn void f(void), g(void);` (C23, every multi-declarator form, 8 of 8 runs): SIGSEGV in `apply_c11_noreturn` (`F/src/decl_spec.c:10811`).
   - `int k1([[gnu::noreturn]] int a);`: SIGSEGV in `apply_noreturn_attr` (`F/src/attribute.c:8503`, `iek_param_type`).
   - `sizeof(int * [[gnu::noreturn]])`: SIGSEGV in about half the runs, exit 0 in the others, where the attribute gate then refuses. The same program ends 2 or 3 from run to run (`A/n/e1.c`, `e3.c`, `e4.c`, `A/sw/nc/f12_s2_n.c`).
   - cerastes: exit 3 or 2, never accepted. No test uses these forms. Not checked on unmodified upstream.
4. A chain holds entries for earlier `__COUNTER__` uses with a null definition (`A/e/c1.c`), which the reader refuses. This is over-refusal only; no such event exists in 95 libc++ plus 44 C headers.
5. `scanning_generated_code` suppresses attribute events (`F/src/macro.c`, `record_unregistered_attribute_event`). The three places that set it scan only front-end text [R, read]. If a user template were instantiated under it, "(b) one event" would see one event where two were expected. Moot while templates are refused; for M5.
6. `pp_invocation_node`'s guard is still a `check_assertion`. The configuration has `CHECKING 1`, `EXPENSIVE_CHECKING 1`, `FULLY_RESOLVED_MACRO_POSITIONS 1` [R, `--dump_configuration`]; no cerastes guard pins it (already Audit P+A item 6).
7. The tag for dropped `[[gnu::…]]` attributes is `unrecognized_attribute`, while `__attribute__((…))` gets `unsupported_attribute` (`known_to_front_end`, `pp_events.cpp:325-337`). Cosmetic; it is test-mutator's F1.
8. The glibc case of `EventsReaderTests` is skipped on darwin, so "a system macro the program invokes" has no macOS twin.
9. For Audit G, not V:
   - `CERASTES_REQUIRES(x < 10` / `#include <sys/cdefs.h>` / `)` passes every gate (`A/e/e03.c`). Clang rejects `#include` inside macro arguments (from memory, not run).
   - EDG in clang mode expands a program macro in a system header's `#pragma pack(pop)` and in `_Pragma("pack(pop)")`, as clang 21 does; gcc 16 does not (`A/cc/pk.c`, `sizeof` 5 against 8). Whether cerastes refuses that program is not determined: it needs a `system_fixture` header with `pack(push, 1)`/`pack(pop)` and `#define pop push`.
   - `#include <linux/cciss_defs.h>` (balanced `#pragma pack(1)`) is accepted.

## What I checked, by the briefing's order

- **Fork storage (`edb71fd4c7..67a4eb8498`) [R, read]:** the chain is still computed in full; only storage is shared. The table is reused only when the new chain strictly extends the last one, and in-place writes land beyond the last chain's length. No lost member. One raise site each for the counter (same block as the increment) and the operator.
- **Once, twice, never [R]:** counter events equal increments in `A/e/v1.c` (`__VA_OPT__`, dropped, stringified and doubled arguments), with the same values as gcc 16 and clang 21. Attribute events are per scan. `skip_over_attributes` consumes without an event only after an error, before a rescan, or in Microsoft mode.
- **Acceptance [R]:** positions are asked positively; seq 0, an unplaceable file, the command line, `<cerastes.h>` and vlibc are all refused (code, plus the seven `EventsReaderTests` programs redone by hand in `A/r`). Over 95 libc++ headers in one unit: 3,679 operator events all accepted, 54,833 attribute events all "system file". Over 44 C headers: 2,115 attribute events, no operator event.
- **Attributes [R]:**
  - 1,125 generated placements (five harmful spellings at every slot of 19 C and 25 C++ forms, `A/sw`): none accepted.
  - 900 `noreturn` placements: accepted only on functions.
  - `noreturn` across 29 declarator placements, C and C++, against gcc 16 and clang 21 (`A/diff`): no placement where a compiler makes a function noreturn and cerastes does not.
  - `__attribute__((noreturn)) void f(void), (*g)(void);` is refused at `g`'s entry.
  - Builtins (`_Exit`, `__builtin_trap`, `__builtin_abort`) and the `_Noreturn` keyword leave no attribute entry in the IL and raise no event (`A/p/b1.c`, `b2.cpp`, `A/n/k1.c`).
  - Pasted, repeated, `-D` and system-macro attributes in dropped positions are all refused.
  - A null name is refused and not dereferenced.
- **Last gate [R]:** every path from `enc.run` to `encoded = true` passes both gates. The order equals the record's. `reported_count()` is the only "other report", and no gate reads it after a flush. A `#warning` and an EDG warning beside a dropped attribute do not suppress the refusal (`A/g/g1.c`). `unknown_event` is exit 3 before anything is judged.
- **Other reproductions:** six new must-fail and two must-verify attribute tests at their lines; the `.vpr` of three tests byte-equal across c1a, tip and old pin.

## Not reproduced, not determined, not read

- **Not reproduced:** the build with `-Werror`, `format.sh`, the walker goldens, the Python suites themselves, the `#include`-line placement of a refused system event (it needs the implementer's temporary switch; see item 2).
- **Not determined:** macOS behaviour (item 8); the two "not determined" points of item 9; whether item 3 reproduces on upstream main.
- **Not arrived:** tables T-E and T-A (`il-analyst-2-report-2.md` was absent at 16:25Z).
- **Not read:** `pp_scan.cpp`, `pragma_gate.*`, `two_readings.*`, `selftest.cpp`, the doc pages, the working tree's `internal/il-inventory.md` addition (Audit G's and E's), `macro_channel.cpp` beyond its main loop, `attribute.c` beyond the scan and skip sites.
