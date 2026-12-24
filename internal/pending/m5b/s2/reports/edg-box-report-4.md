# edg-box, report 4: pass 2, the final rehearsal (cerastes 876c57f670, pin c8a18a5c47 -> tip 707518db46)

Marks: [R] run or read this session, [I] inferred. This workstation, lane `m5b-box`, fork tree `box/compiler` at
707518db462d. 8 jobs, `nice -n 15`, 16 GB, beside the full check and other sessions. Paths below are under
`build/m5b/s2/box/`; the lists are in `lists-final/`.

## Outcome
- **No must-fail test would now verify.** All `.vpr` and maps written at both are identical (15,266 entries); none new;
  6 gone, the three `fnptr_typedef_repeated*` tests, now refused (below). No rejection vanished without a named commit. [R]
- cerastes builds against the tip with no patch of its own (only the lane's probe switches, inert without variables). [R]
- **One new thing for the plan: three M4.7 tests flip, not the two of record draft 4, and one is a must-verify**
  (`tests/memory/fnptr_typedef_repeated.c`): its `expect:` needs the owner's word. [R]
- **The two readings agree as at the pin:** 21,409 (file, mode) runs of every `.c`/`.cpp` in `tests/` and `doc/`, the
  results and texts identical at both (21,303 same; 82 differ and 24 "preprocessor failed", all in 61 files that expect
  `rejected`). [R: `lists-final/readings/`; a probe switch ran the comparison even where the front end or encoder refuses]
- The front end's own `noreturn` events: a fork bug against its own `ext_intf.rst`; a small fix is proposed below.

## What the pin move changes (replaces the older tables)
| Test, page or text | What changes at the tip | Cause | `expect:` line changes? |
|---|---|---|---|
| `tests/scalar/negative/reject_pragma_gcc_diagnostic.c` (c23, c++20) | accepted: its only refusal was #1675 | `d2a3c083a1` | yes (L8, L13) |
| `tests/il/m3/p3d_diag_pragmas.cpp` | warning at L17 gone | `d2a3c083a1` | yes |
| `tests/memory/negative/reject_qualified_pointer_init.c` (L13), `_arg.c` (L18), c23 | EDG's `bad_initializer_type`, `incompatible_param` for `cerastes-unsupported_expression` | `b342742109` | yes |
| `tests/memory/negative/reject_const_laundering_{arg,init}.cpp` | the same errors, now EDG's own (`#167-D` warnings before) | `286277e217` | no |
| `tests/annotations/negative/generic_lambda_pack_in_template_contract.cpp` | `expansion_contains_no_packs` at L12 gone; three errors stay | `182106dd22` [I: by subject] | yes |
| `tests/annotations/negative/forall_function_template_decltype{,_plain_param,_unused}.cpp`; page example `annotations/errors/forall_decltype_parameter.cpp` | EDG's `bad_attribute_template_substitution` at the same line for `annotation_substitution_error` (and no second error) | commit R (`ecc39582bd` and after) | yes, four |
| `tests/annotations/negative/lemma_reject_unanchored_hand_assert_{deprecated,extension}.c` (c23, c++20), `_extern_c.cpp` | EDG's `spec_only_not_alone` (#3656) for `cerastes-ghost`, same line (5 runs; the listing loses the routine) | `3cc9c9c876` | yes |
| **new** `tests/memory/fnptr_typedef_repeated.c` (c23, c++20; **verified** at the pin) | #3607 at L12: `typedef first_fn *FP; typedef int (*FP)(int x);` | question 744 (`dff5527ddb`, `40683ddb78`, `86a19a1bf5`) | **yes: a must-verify is lost** |
| **new** `tests/memory/negative/fnptr_typedef_repeated_plain_first.c` (`error check @ L18`), `_requires.c` (`error precondition @ L25`) | #3607 at L12 | the same | yes |
| record 0076, "Known limit (question 744)" (item 9's list, L301) | the limit is gone: the second declaration is an error | the same | - (record; `annotations.adoc` L419 then holds for a pointer typedef too) |
| `tests/annotations/negative/template_predicate_returns_int.cpp` | listing gains `eok_bool_cast` in each instance's contract; same diagnostics | `250fb5d9c4` | no |
| raw texts of 38 `ghost_*`/`lemma_*` runs; `annotations.adoc` L2023, 2059-2061, 2098, 2120 (`#3618`, `#3620`-`#3622`, `#3628`) | error numbers +22 (3617.. to 3639..) | upstream merge | no; the page's numbers do |
| raw texts of `pp_value_wraps` (16 test runs, 2 of `verifying/pp_value_wraps_rejected.c`) | #3634 to #3657 (+23); the driver uses the tag | upstream merge and the tip's messages | no |
| `#pragma GCC ivdep` before a loop, annotations in front (no test) | **accepted** (reaches Silicon); #1675 at the pin. F-A, "Owed" 1: **unsound without a refusal by name**. Run again here (`probes-ivdep/`) | `5e001111a4` | - (a new must-fail test) |
| `__remove_pointer(int*)` as statement, first parameter, functional cast, under `sizeof` (no test) | accepted, Viper written (session 1 verified the four); `__remove_extent(int[n++])` refused as a VLA | `06d634f299` | - |
| subscript of a prvalue array: `__is_lvalue_reference`, `__is_same` of it (probes `fd/b4, b5, c2`; no test) | the trait folds as clang and g++ do (warning #111 gone; `int [2]` to `int [1]`); refused by cerastes at both | `dba3b930f3` (F-D) | - |
| ghost code in a GNU statement expression in a constant context (probes `m1-item2/*`, `if_constexpr`) | EDG's #28 for `cerastes-ghost`; refused at both | `6843491205` | - |
| flags cerastes does not set yet: `RAF_INCOMPLETE_PLACE_OPERANDS` (745), `RAF_FIRST_DECLARATION` (Q) | nothing changes: `fn_type_contract_owns_incomplete.c` is as at the pin | - | the pin move's own flip (745) |

Not changed [R]: walker oracle (136 goldens, 1,924 facts, 0 failed at both); `--dump_configuration` (build date, tree
path, two "not defined" lines); `.vpr` of every other test.

## Totals, pin against tip [R]
| What | Result |
|---|---|
| `regen_vpr.py` / `vprdiff.py --strict-new` | 15,272 entries at the pin, all written; tip 15,266, all identical, 6 missing |
| `rejections.py`, 5,806 runs | 8,225 lines to 8,221; 13 runs changed; 13 header mismatches |
| `rejtexts.py`, 5,806 runs | 69 differ: 54 numbers only, 15 otherwise (the 13 and `reject_const_laundering` x2) |
| other rejected/front-end runs, 134 | 4 differ (page example, p3d, the two number-only) |
| walker listing, 11,575 files | 18 differ (all in the table) |
| probes (373) | 15 differ, 4 newly write Viper (`tt/*`); `probes-ce` (14): 1 text differs; `probes744` (8): `td_ptr.c`, `.cpp` accepted at the pin, #3607 at the tip |
| `run_tests.py`, the 617 `golden`/`frontend-*` files at the tip | 1,461 passed, **6 failed** (the three `decltype`, the page example, `generic_lambda_pack`, `p3d`), 2 skipped (macOS); native-ok clang 381, GCC 381 |

## Row Pc + A (row I is in this tree's driver since question 1021: nothing left to probe) [R]
- All `.vpr` identical to the tip's: **no verified or `error` test is refused.** Page examples, listing: nothing.
- 46 rejected runs change, 29 files: **Pc 34 runs, 21 files** (the `pp_*` negatives, each gains the event);
  **A 12 runs, 8 files**, of which **9 runs, 5 files** are written attributes (`lemma_reject_local_attribute_alignas.c`,
  `reject_attribute.cpp`, `reject_fallthrough_clang.c`, `reject_label_attribute.c`, `_unrecognized.c`) and **3 runs,
  3 files are the front end's `noreturn`** (below). Probes: `x745audit/r1.c*` (`edg::r_place`), as in report 3.
  Lists: `lists-final/lists/rowPcA-rejections-changed.txt`, `noreturn-events.txt`.
- **`noreturn` without an entry, on its own:** every such event in every run is the front end's (no written one is
  dropped). Own files: `reject_builtin_trap.c` L12, `reject_builtin_unreachable.c` L12,
  `reject_reserved_underscore_exit_noreturn.c` L8 (`_Exit`). System: `/usr/include/stdlib.h` L790 (`_Exit`), libc++
  `__utility/unreachable.h` L23.
- **Positions:** 2,911,841 IL entries of source attributes, each with an event of the same name at the whole position
  (M4.7's tests included). Events without entry: own 261, system 6,487, walk-mode 4,059
  (`lists-final/lists/events-positions-pass2.txt`).

## The front end's own `noreturn` events [R read, fork at 707518db46]
**Where.** `builtin_defs.h` holds builtin types as text, 14 of them with `__attribute((noreturn))` (the only attribute
there). A declaration whose name has a `__builtin_` twin (`decls.c` 8746: the program's `void _Exit(int)`) or the
first lookup of a builtin's name (`lexical.c` 4746, 4930, 18481; `expr.c` 6464) calls `load_matching_builtin_function` (`sys_predef.c` 1381) ->
`builtin_function_type_for_index` (1024) -> `builtin_function_type` (952: sets `scanning_generated_code` at 981, inserts
the text at `pos_curr_token`, 991) -> `type_name` -> ... `scan_attribute` (`attribute.c` 4358) ->
`record_unregistered_attribute_event` (4456; `macro.c` 1732). Each type text is parsed **once per unit**
(`builtin_type_table`), so whether a program's own `_Exit` or `__builtin_trap` raises it depends on what came first.

**What tells it from a written one.** Nothing in the event: position of the builtin's name, `af_gnu`, no namespace,
`noreturn`, no chain. In the source no attribute stands there, but a reader cannot rely on text (macros).

**Proposed (fork, one condition with a test):** record no event while `scanning_generated_code` (`in_generated_code()`,
`scope_stk.h` 2030), at `attribute.c` 4455. `ext_intf.rst` ("Attribute events") already says the attributes the front end
makes raise none, so today's behaviour contradicts it. The flag is set at three places (`sys_predef.c` 981, `decls.c`
23486, `lexical.c` 29771), each scanning the front end's own text [I: that no source token is scanned under it is from
reading these three, not run]. Without the fork fix the reader must let `noreturn` without an entry pass, which would also
pass a written `noreturn` that the IL dropped [I; none seen in these runs]. Until then: `void _Exit(int);` without
`<stdlib.h>` before it verifies today and row A refuses it (probes `bi2/_Exit.c*`, `bi/decl_Exit.c*`); no test has it.

## Run notes [R]
- **No Silicon verdict was computed.** `rejections.py`, `rejtexts.py`, the extra runs: a lane switch ran `/bin/false`
  for Java (so `reject_pragma_gcc_diagnostic.c` reads "Silicon did not produce a verdict" at the tip, and
  `scripts/rejections_nosil.py` records it as accepted). `regen_vpr.py` and the probes use the `silicon_timeout` hook
  as always (timeout 0).
- `run_tests.py`: one run; a first start failed at once on `tests/README.md` in my file list and ran nothing.
- The first `tip3` start did not begin: I passed a wrong full SHA and the script's check refused it.
- Load went to 93 (the check, `m4.7`, `s12`, `mutate-locals`; mine at nice 15). The check's log had no `FAIL` line and no
  timeout with a positive limit at 22:42Z; I was not told to stop.
