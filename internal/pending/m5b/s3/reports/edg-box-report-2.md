# edg-box, report 2: the rehearsal at the fork's tip db189714a1 (this table replaces the older ones)

Marks: [R] run or read this session, [I] inferred. cerastes `2b89274e95` (the landed `788cb96544` changes only two pages'
text, a record, a plan and the lint under it), pin `c8a18a5c47` -> fork tip `db189714a167aa5424cb7efd82236791b8250715`.
`cerastes-m5b` has since moved to `e5ec37889c`; nothing under `src/` differs from `db189714a1` [R].
Files under `build/m5b/s3/box/`.

## Outcome
- **No must-fail test would verify.** 15,528 `.vpr` and maps are byte-identical to the pin's; 6 of 15,534 are gone (the
  three `fnptr_typedef_repeated*` tests, now refused). The only rejected test now accepted is
  `reject_pragma_gcc_diagnostic.c` (`d2a3c083a1`). No rejection vanishes without a named commit. [R]
- **Ghost code and lemmas** (392 files with either): no verified or `error` test is refused (634 Viper and map entries
  identical). Beyond the five known runs' files, two tests change their diagnostic: `lemma_reject_call_in_code_before_lemma.c`
  and `lemma_reject_call_later_lemma.c`. The later rules (block `extern` or function declaration, using-declaration of a
  ghost, hidden friends, friend declaration, generic lambda) change **nothing** in cerastes's tests or pages. [R]
- cerastes builds against the tip with no patch of its own. [R]

## Which row was run at which tip [R]
| Run | 26e955d4da | 6cf63d29dd | db189714a1 |
|---|---|---|---|
| build, regen + vprdiff, rejections, raw texts, extra, listing, oracle, ghost/lemma | run | run | run |
| probes (1,875), the two readings | run | run | not run (nothing above differs from 6cf63d29dd) |
| `run_tests.py`, the 617 `golden`/`frontend-*` files | run | not run | not run (listing and rejections identical to 26e955d4da) |
| row Pc + A | all steps | regen, vprdiff, rejections (then stopped) | not run |

Between the three tips: `.vpr`, rejection record, raw texts, extra runs and listing are identical; readings identical
(26e/6cf); one probe's message differs (a race of the no-Silicon hook: `/bin/false` can end before the 0 s limit; 8 reruns
give the usual message).

## What the pin move changes
| Test, page or text | What changes at the tip | Cause | `expect:` line changes? |
|---|---|---|---|
| `tests/scalar/negative/reject_pragma_gcc_diagnostic.c` (c23, c++20) | accepted: its only refusal was #1675 | `d2a3c083a1` | yes (L8, L13) |
| `tests/il/m3/p3d_diag_pragmas.cpp` | the warning at L17 is gone | `d2a3c083a1` | yes |
| `doc/.../pages/verifying.adoc` L1954 (and record 0017 item 2) | `#pragma GCC diagnostic` is no longer refused | `d2a3c083a1` | page text |
| `tests/memory/negative/reject_qualified_pointer_init.c` (L13), `_arg.c` (L18), c23 | EDG's `bad_initializer_type`, `incompatible_param` for `cerastes-unsupported_expression` | `b342742109` | yes |
| `tests/memory/negative/reject_const_laundering_{arg,init}.cpp` | the same errors, now EDG's own (`#167-D` warnings before) | `286277e217` | no |
| `tests/annotations/negative/generic_lambda_pack_in_template_contract.cpp` | `expansion_contains_no_packs` at L12 is gone; three errors stay | `182106dd22` [I: by subject] | yes |
| `tests/annotations/negative/forall_function_template_decltype{,_plain_param,_unused}.cpp`; `doc/.../examples/annotations/errors/forall_decltype_parameter.cpp` | `bad_attribute_template_substitution` for `annotation_substitution_error`, same line | commit R (`ecc39582bd` and after) | yes, four |
| `tests/annotations/negative/lemma_reject_unanchored_hand_assert_{deprecated,extension}.c` (c23, c++20), `_extern_c.cpp` | `spec_only_not_alone` (#3656) for `cerastes-ghost`, same line (5 runs; the listing loses the routine) | `3cc9c9c876` | yes |
| **new** `tests/annotations/negative/lemma_reject_call_in_code_before_lemma.c` (c23, L16), `lemma_reject_call_later_lemma.c` (c23, L18) | `spec_only_redeclares` (#3640, "was declared before") for `cerastes-ghost`, same line; still rejected | `ffe55e1e63` | **yes, two** |
| `tests/memory/fnptr_typedef_repeated.c` (c23, c++20; **verified** at the pin) | #3607 at L12 (`typedef first_fn *FP; typedef int (*FP)(int x);`) | question 744 (`dff5527ddb`, `40683ddb78`, `86a19a1bf5`) | **yes: a must-verify is lost** |
| `tests/memory/negative/fnptr_typedef_repeated_plain_first.c` (`error check @ L18`), `_requires.c` (`error precondition @ L25`) | #3607 at L12 | the same | yes |
| record 0076 L301 "Known limit (question 744)" | the limit is gone; `annotations.adoc` L419 then holds for a pointer typedef too | the same | record |
| `tests/annotations/negative/template_predicate_returns_int.cpp` | the listing gains `eok_bool_cast` in each instance's contract; same diagnostics | `250fb5d9c4` | no |
| raw texts of 38 `ghost_*`/`lemma_*` and related runs; `annotations.adoc` L2032 (#3628), L2068-2070 (#3621, #3620, #3622), L2107 (#3618), L2129 (#3628) | error numbers +22 (to 3650, 3643, 3642, 3644, 3640, 3650) | upstream merge | no; **the page's numbers do** |
| raw texts of `pp_value_wraps` (16 test runs, 2 of `verifying/pp_value_wraps_rejected.c`) | #3634 to #3657 (+23); the driver uses the tag | upstream merge and the tip's messages | no |
| `#pragma GCC ivdep` before a loop (no test) | **accepted** (reaches Silicon), also with annotations between pragma and loop (warning #607); #1675 at the pin. **Unsound without a refusal by name** ("Owed" 1) | `5e001111a4` | a new must-fail test |
| `__remove_pointer(int*)` as statement, first parameter, functional cast, under `sizeof` (no test) | accepted; `__remove_extent(int[n++])` refused as a VLA | `06d634f299` | - |
| subscript of a prvalue array (probes `fd/b4, b5, c2`; no test) | warning #111 gone, `int [2]` to `int [1]`; refused by cerastes at both | `dba3b930f3` | - |
| ghost code in a GNU statement expression in a constant context (probes `m1-item2/*`, `ce/if_constexpr`) | some of them EDG's #28 for `cerastes-ghost`; refused at both | `6843491205` | - |
| the front end's own `noreturn` events (builtins' types; `void _Exit(int);`) | **gone**: no `noreturn` event without an IL entry in any run, so the pin move's attribute rule needs no `noreturn` in its allow-list for them | `1fb8e95a7b` | - |
| flags cerastes does not set yet: `RAF_INCOMPLETE_PLACE_OPERANDS` (745), `RAF_FIRST_DECLARATION` (Q) | nothing changes by itself [I: no test differs] | - | the pin move's own flip (745) |

Not changed [R]: walker oracle (136 goldens, 1,924 facts, 0 failed at pin and tip); `--dump_configuration` (build date, tree
path, two "not defined" lines); the two readings (21,773 runs, identical to the pin's, at 6cf63d29dd); every other `.vpr`.

## Totals, pin against tip [R]
| What | Result |
|---|---|
| `regen_vpr.py` / `vprdiff.py --strict-new` | 15,534 at the pin; 15,528 at the tip, all identical, 6 missing |
| `rejections.py`, 5,880 runs | 8,330 lines to 8,326; 15 runs differ from their header |
| `rejtexts.py`, 5,880 runs | 71 differ: 54 numbers only, 17 otherwise |
| other rejected and front-end runs, 162 | 4 differ (page example, `p3d`, two numbers only) |
| walker listing, 11,758 files | 20 differ (all in the table) |
| `run_tests.py` at 26e955d4da | 1,459 passed, **8 failed** (three `decltype`, the page example, `generic_lambda_pack`, `p3d`, the two `lemma_reject_call_*`), 2 skipped (macOS); native-ok clang 381, GCC 381 |
| probes (1,875) at 6cf63d29dd | 56 outputs differ, all from the rows above or: array comparison warning (`4803978d83`), thread-local templates (`432d3e2865`), constexpr temporary destructor (`cec8742746`), `inline noinline` warning gone (`4047642c3f`), numbers, the race; none reaches a test or page |

Front-end internal errors in old audit probes (`audit-r-probes/p8/b14, b15`, `x1010/b19, i1`: #2656; `audit-i/e4`) and one
time limit (`audit-pa/internal_CC_2719.c`) are the same at pin and tip (only EDG's source lines moved): fail-closed, not new.

## Row Pc + A [R]
- All `.vpr` identical to the tip's: **no verified or `error` test is refused**; page examples and listing unchanged.
- 43 rejected runs in 26 files change: Pc 34 runs, 21 `pp_*` files; A 9 runs, 5 files
  (`lemma_reject_local_attribute_alignas.c`, `reject_attribute.cpp`, `reject_fallthrough_clang.c`,
  `reject_label_attribute.c`, `_unrecognized.c`). The record is identical at 26e955d4da and 6cf63d29dd.
- Session 2's three front-end `noreturn` files (`reject_builtin_trap.c`, `_unreachable.c`, `_Exit`) no longer change.
- Probes: 18 change, all already refused, each now by the event of a test attribute `edg::r_*`.
- Positions: the only own-file IL attribute entries without an event of the same name at their position are `using edg:`
  prefixes in two probes (session 2's known class).

## For the pin move, and limits of this run
- Lane patch, uncommitted: two inert switches in `src/driver/verify_main.cpp` (no Silicon; readings only). No Silicon
  verdict was computed.
- The probe groups session 2 did not pack are written again (`scripts/remade_probes.py`), not byte copies.
- Packed for `internal/pending/m5b/s3/part-e/`: `box/lists-final.tar.xz` (164 KB: lists and diffs, records, scripts with
  the row patch, steps, stamps).
- Left in place for your decision: the lane `.claude/worktrees/m5b-box` (5.7 GB, `build/override` at db189714a1) and
  `build/m5b/s3/box/` (about 6 GB, of it the `--shared` fork clone 4.7 GB). No process or unit of mine runs.
