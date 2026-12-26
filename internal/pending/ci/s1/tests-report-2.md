# tests agent, report 2 (CI side session: rule (d)'s three conditions on a use), 2026-12-25

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/ci. Binaries: "earlier" = a4f9ac1c (copy: build/ci/s1/tests/bin-a4f9),
"fixed" = 42969275 (BUILT 20:00:19Z; copy: build/ci/s1/tests/bin-fix). All claims [R] unless marked [I]. Nothing committed.

## Verdict
No shape I tried gets past the fixed binary. It refuses every exempt-looking use that arrives without its suffix.

## Files
- scripts/testdata/system_fixture/include/sysfix_stdint_shapes.h: new macros SYSFIX_APART_LEFT, SYSFIX_Q_SYSFIX_UL_C,
  SYSFIX_APART, SYSFIX_PASTED_USE, SYSFIX_SHADOW, SYSFIX_SHADOWED, SYSFIX_PASSED, SYSFIX_UL_GROUPED, SYSFIX_UL_SIGNED.
- tests/scalar/negative/pp_system_constant_use.c (new, add -N): 5 lines, `rejected cerastes-ambiguous_source_text`, each naming
  the constant.
- tests/scalar/pp_paste_system_constant_use_ok.c and its _wrong twin: one more term
  (`SYSFIX_UL_GROUPED > 0 && SYSFIX_UL_SIGNED > 0`), now r == 16 and r == 15.

## 1. The three conditions (pp_system_constant_use.c)
| line | earlier binary | fixed binary | gcc-16, clang-21, g++-16, clang++-21 |
| APART `(-1 < LEFT(UL_C(n)))` | VERIFIED the true branch (wrong) | refused, names n | condition false |
| PASTED_USE (`## UL_C(n)` in the list) | refused for the constant already | refused | false |
| SHADOWED (`UL_C` is the list macro's parameter) | refused for the constant already | refused | false |
| `SHADOW(SYSFIX_ID2)` on the program's line | refused for the constant already | refused | false |
| PASSED `(0 < ID2(UL_C(n)))` | verified (and right: over-refusal now) | refused, names n | true |
The earlier-binary column is from the same shapes under SYSFIX_P_ names (build/ci/s1/tests/attack/). PASSED uses `0 <`:
with `-1 <` the front end's own pp_value_wraps (#3634) refuses it on both binaries.

## 2. Still verified
pp_system_limits_ok.c (glibc's four), SYSFIX_UL_PAREN, SYSFIX_UL_GROUPED, SYSFIX_UL_SIGNED (`+`; `-` on an unsigned constant
wraps and is pp_value_wraps's own refusal [I], so I used `+`).

## 3. Attacks (all compilers take the FALSE branch for each unless said; "claim" is `r == 1`, the true branch)
Sources: build/ci/s1/tests/attack/ (header sysfix_probe_attack.h), attack2/hdr/; logs a4f9.log, a4f9-2.log, fix.log.
| shape | earlier binary | fixed binary |
| t1 the `(` of the pasting macro's call from another macro (`OPEN` = `LEFT (`) | refused (paste) | refused (constant) |
| t2 the same, list balanced in its text | refused (paste) | refused |
| t3 the `(` comes in as an argument of a function-like list | VERIFIED (wrong) | refused |
| t4 function-like list the program calls | refused (paste) | refused |
| t5 C only: `#define xor LEFT`, `xor(UL_C(n))` | VERIFIED (wrong) | refused |
| t7 as t1, list in parentheses as a whole in its text, the closer from a macro | VERIFIED (wrong) | refused |
| t8 as t3, same balance | VERIFIED (wrong) | refused |
| t9 name and `(` from two macros, inside an argument (compilers: TRUE, the number is suffixed first) | verified (right) | refused (over-refusal) |
| t6 the program redefines `UL_C` (identity, or empty) | refused `program_macro_in_system_file` | same |
| t6 with glibc: program redefines `__UINT64_C` | - | refused `annotation_macro_changed` |
| push_macro/undef/define/pop_macro restoring a -D identity | - | refused `program_macro_in_system_file` |
| the same with no -D (M undefined at the condition) | - | refused, front end #59 |
| `%:%:` for `##` | - | refused (constant) |
| `$`, UTF-8 and UCN names before the `(` | - | refused |
| comment and line splice between name and `(` | - | refused |
| `sizeof` as the pasting macro's name; `__VA_ARGS__(`; a parameter `f(`; GNU named variadic parameter as M | - | refused |

## 4. Record wording against the binary: they agree on every row tried
22 suffix spellings (u U l L ll LL, ul/lu in all cases, ull/llu in all mixes) accepted; `lL`, `Ll`, `ulL`, `lLu` refused for the
paste; `uu`, `LLL` refused by the front end itself; `M(5u)` in a list refused; `M(0x8000000000000000)` with `(v ## L)` accepted.

## 5. Final checks (fixed binary)
`MEM_ONE=24G memrun python3 scripts/run_tests.py -v -j 1` over 48 files (all new tests, both register tests, pp_value_wraps*,
source_*paste* in tests/scalar and negative): `158 passed, 0 failed, 1 skipped, native-ok runs: clang 31, GCC 31`, exit 0
(build/ci/s1/tests/run_tests-2.log). `--check-headers`: `14067 of 14067 headers ok, 0 orphan golden files, 1 skipped`.

## Outside my files (as in report 1, not made by me)
SystemFixtureTests in scripts/test_run_tests.py and tests/README.md line 431.

Not run: check.sh, test_run_tests.py. Probe headers are removed (the fixture directory holds the 8 old headers and
sysfix_stdint_shapes.h). No counsel call. None of my processes is left.
