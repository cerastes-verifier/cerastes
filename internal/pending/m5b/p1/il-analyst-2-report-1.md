# il-analyst-2, report 1: the causes of every difference, pin c8a18a5c47 against tip 9a224d16f2 (2026-12-26)

[R] run or read in this session; [I] inferred. `D` = `S/il-analyst-2`. `T` = `tests/`, `AN` = `T/annotations/negative/`,
`MN` = `T/memory/negative/`. Input: edg-backend-E's report 2 and lists (`S/edg-backend-e/lists/`). counsel: 0 calls. No Silicon.

## Outcome
- **No difference is without a cause** (test files, doc example, listing, probes, numbers). Each was reproduced by building
  cerastes `6be6ba957d` on EDG with the one commit: a fork commit against its parent, an upstream commit applied alone onto the
  pin [R]. Exceptions: EDG source line numbers in 4 internal errors, and #3618's own number, come from the upstream merges as a whole.
- **One thing nobody has reported: after the flips `scripts/test_run_tests.py` `RealTagCoverageTests` fails** (run on a scratch copy
  with the decltype lines flipped: OK before, FAILED after) [R, scratch copy since removed]: "the diagnostic `annotation_substitution_error` has no
  frontend-error or rejected test and no entry in UNTESTED_BY_FRONTEND_ERROR". Its only tests are the four decltype files.
  Proposed (scripts/ and tests/README.md, no `expect:` line): put it back into `SELFTEST_ONLY_TAGS` (the self-test hook still
  fires both branches, `ChecksSelftestTests` L21357-21365), fix that test's comment at L21354-21356 and tests/README.md L564-570.
  No other source reproducer is known [I: not searched; ecc39582bd's purpose is that EDG is never silent].
- Nothing else that a must-fail test was there to catch is lost; details below.

## Outside the plan's §1 table (test and doc files)
| File | mode | old | new | commit | `expect:` changes? |
|---|---|---|---|---|---|
| AN `forall_function_template_decltype.cpp`, **second line** | c++20 | also `cerastes-unsupported_annotation_expression` L10 | gone: EDG's error stops the back end (`cfe.c` "Do not run the back end if there were errors") | `ecc39582bd` | **yes, beyond §1** (question) |
| doc `annotations/errors/forall_decltype_parameter.cpp`, **second line** | c++20 | the same, L9 | the same | `ecc39582bd` | **yes, beyond §1** (question) |
| AN `template_predicate_returns_int.cpp` (walker listing only) | c++20 | instance's contract: `eok_call` of type int at col 37 | `eok_bool_cast` around it, col 31; same diagnostic L9 | `250fb5d9c4` | no |
| MN `reject_const_laundering_{arg,init}.cpp` | c++20 | `#167-D`/`#144-D` (warnings made errors by verify) | `#167`/`#144`, EDG's own errors (walker exit 2) | `286277e217` | no |
| ghost/lemma/spec-only runs (54 rej-out, listing none) | both | #3617..#3629 | +22 | `81af5f444b` (merge of upstream: 22 messages before the fork's) | no; page numbers in `annotations.adoc` |
| `pp_value_wraps` runs, doc `verifying/pp_value_wraps_rejected.c` | both | #3634 | #3657 (+23) | `81af5f444b` +22, `3cc9c9c876` +1 (`ec_spec_only_not_alone` stands before it) | no (tags) |

**Right for the program?** gcc 16 / clang 21 (`-fsyntax-only`, `-std=c23` / `-std=c++20` with libc++) [R]:
- decltype (4 files): both accept (annotations vanish); refused at both pins at the same line. Fail closed. What is lost: the only
  *source* test of the encoder's refusal of an `enk_error` node (second net behind EDG); the self-test hook keeps it. The two
  headers' "Pins:" text and `annotations.adoc` (both errors named) must change with the lines.
- `template_predicate_returns_int`: both accept; `cerastes-predicate_not_bool` unchanged. Nothing lost.
- const laundering: both reject. Right; nothing lost.

## Inside §1 (causes; each outcome is exactly §1's "To" except the two second lines above)
| File (runs) | old | new | commit | gcc 16 / clang 21 |
|---|---|---|---|---|
| `T/scalar/negative/reject_pragma_gcc_diagnostic.c` (c23, c++20) | #1675 L8, L13 | accepted (verified: edg-backend-E) | `d2a3c083a1` | accept / accept: right |
| `T/il/m3/p3d_diag_pragmas.cpp` | six warnings | #1675 L17 gone | `d2a3c083a1` | accept: right |
| MN `reject_qualified_pointer_init.c` L13, `_arg.c` L18 | `cerastes-unsupported_expression` | `bad_initializer_type`, `incompatible_param` | `b342742109` | gcc rejects, clang warns: rejection right. cerastes's own refusal is still tested (`reject_const_cast_launder.c`, `reject_qualified_pointer_both.cpp`, `reject_pure_pointer_qualification_implicit.cpp`) |
| AN `generic_lambda_pack_in_template_contract.cpp` | 4 errors L12 | without `expansion_contains_no_packs` | `182106dd22` (now proved, not by subject) | accept; the dropped error was EDG's spurious one (GH #491): right, still 3 errors |
| AN `forall_function_template_decltype{,_plain_param,_unused}.cpp`, doc example | `annotation_substitution_error` | #1867 `bad_attribute_template_substitution` | `ecc39582bd` (its parent `294ac59c69` and the upstream merge alone keep the old error) | see above |
| AN `lemma_reject_unanchored_hand_assert_{deprecated,extension}.c` (c23, c++20), `_extern_c.cpp` | `cerastes-ghost` | #3656 `spec_only_not_alone` | `3cc9c9c876` | both accept; refused at both pins. The anchor rule stays tested (`lemma_reject_unanchored_{raw,hand_assert,hand_anchor,...}`) |
| AN `lemma_reject_call_in_code_before_lemma.c` L16, `lemma_reject_call_later_lemma.c` L18 (c23) | `cerastes-ghost` | #3640 `spec_only_redeclares` | `ffe55e1e63` | first: both reject; second: both accept. Refused. cerastes's item 16 (b) message stays in 3 tip runs (`lemma_reject_name_namespace_variable`, `_overload_after_real`, `_overload_before_real`) |
| `T/memory/fnptr_typedef_repeated.c`, MN `_plain_first.c`, `_requires.c` | verified, error L18, error L25 | #3607 L12 | `dff5527ddb` | all accept: a new EDG rule (744), a must-verify lost as §1 says |

## Probes: the 56 programs whose outcome or text changed (`lists/pin-tip-probe-classes.txt`)
| Programs | change | commit |
|---|---|---|
| remade/ivdep x4, p01, p01b, p02, p03, p03b, p03c | #1675 gone, later refusals or accepted | `5e001111a4` |
| remade/tt x6, d3, d3b | type-transform builtins accepted; `__remove_extent` refused as VLA | `06d634f299` |
| remade/p744 td_ptr x2, fork-asks fp1, fp2 | accepted to #3607 | `dff5527ddb` |
| 744-in-cerastes/alias | "a template" to #3607 | `86a19a1bf5` |
| p07, p07c | cerastes's refusal to #513/#144/#167 | `b342742109` |
| p07b, n1_init, n1_ret, n1_write | #513/#144/#167/#120 EDG errors | `286277e217` |
| m1-item2 x5, remade/ce/if_constexpr | `cerastes-ghost` to #28 | `6843491205` |
| k01/b2 | #308 to #3650 | `bba3d6ac3a` |
| k01/c1 | `cerastes-ghost` to #3640 | `ffe55e1e63` |
| k01/a1 | `cerastes-ghost` to #3650 | `9b9b68ac0e` |
| k01/b3 | `cerastes-ghost` to #3650 | `c2a98463af` |
| k01/i1, i2 | cerastes's two refusals to #3649 | `0cb1edf820` |
| k01/b1 | number only | `81af5f444b` |
| audit-1010/g1 | one more error #3656 (+ numbers) | `3cc9c9c876` |
| fd/b4, b5 | warning #111 gone | `dba3b930f3` (stock cpfe) |
| fd/c2 | `int [2]` to `int [1]` | `dba3b930f3` |
| p08 | new #430-D at L5 / new #3618-D at L6 (two commits) | `ee3b38ed5d` (stock cpfe: absent at its parent `714c29c174`) / `4803978d83` |
| p09 | #2501/#2502 gone, cerastes refuses | `432d3e2865` (`ea7889327e` alone changes nothing here) |
| p10, needs/p10 | `call_without_contract` to `enk_object_lifetime` | `cec8742746` |
| p13 | #1675 gone | `d2a3c083a1` |
| p17 | warning #1625-D gone | `4047642c3f` |
| b14, b15, b19, i1 | same internal error #2656, EDG's source line only (exprutil.c 4882→4955, 16064→16313; 4946/16256 already at `81af5f444b`) | `81af5f444b` and later merges [I for the rest of the shift] |

Listing (20), rej-out (17 non-number), extra (2 non-number), the 8 run_tests failures and the 6 gone `.vpr` pairs are the rows
above [R: lists]. Two readings, `.vpr`, walker oracle: no difference. `--dump_configuration`: build date, tree path,
`BUILD_IDENTIFIER`/`DEMO_VERSION_ID` lines (upstream's version string).

## How to repeat
`D/at.sh <label> <ref> [commit...]` (scratch EDG clone, incremental build, `D/bisect/bins/<label>/`; the binaries are removed, binaries and source checkouts removed: re-create with `git clone --no-checkout --shared /home/matt/Documents/cerastes/edg-compiler D/bisect/edgsrc`, a rebuild takes about a minute), `D/run.sh <label> <std>
<test>` (tree of `6be6ba957d`), `D/probe.sh <label> <probe>`, `D/stock.sh <ref> <label>`. For states before the fork's pin merge
the scratch driver drops `--diag_error=pp_value_wraps` and `--separate_pp_tokens` (`D/build.sh`).
