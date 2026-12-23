# edg-fork-p report 2: Part P built

**Outcome.** One commit on `m5b-p`: `c759f65083` (in `p/COMMITS.txt`). Interface, events, chain, PCH saving, test
switch, five test files, `ext_intf.rst` section and `src/pending_changes/gh-preprocessing-events.txt`. No trailer, not
pushed. No IL structure change (one new field in the front end's `a_source_line_modif`).

## Proofs [R]
- Stock build clean. Tests `changes/GH-pp-events{.sft.c,.sft.cpp,-chain.sft.c,-chain.sft.cpp,-ms.sft.cpp}`: 11 cases
  pass on the commit with `cpfe` and `cpfe-cp`, with and without code generation; all 11 fail on the parent (rc 4: the
  option does not exist, which is all a parent can show for a new interface).
- A second configuration with `MACRO_INVOCATION_TREE_IN_IL=1` (needs `COMPILE_MULTIPLE_TRANSLATION_UNITS=0`,
  `p/tree`): the same 11 pass, the same positions.
- PCH, by hand (the harness has no two-step test): `--create_pch` without the listing option, then `--use_pch` with
  it: the header's two events are listed, the counter continues. Needs `setarch -R` on this machine, on the parent
  too (the PCH is not reused under address randomisation).
- Events recorded over all `changes/`, `regressions/` and every test with `__COUNTER__`, `_Pragma`, `--pcc` or PCH
  (3466 cases): no internal error (six regex hits are "static assertion failed" texts, the same on the parent).
- Random macro programs (`p/fuzz/fuzz.py`; oracle: defining m as empty may remove only events that had m in their
  chain): 0 violations over about 1,500 programs with events in gcc C, Microsoft, C++ and tree-on modes.

## Routes and their tests
| Route | Test |
|---|---|
| replacement list, pasted name, paste lexed again, `__VA_OPT__`, `-D` macro, `#if`, system header (and its macro), top level, argument used twice | `GH-pp-events.sft.c[pp]` |
| no event: unused argument, operand of `#` or `##`, skipped group | the same (the whole list is matched) |
| `W` shape; nested `_Pragma`, also through an object-like macro; name left in an argument; name formed inside, arguments outside; `__VA_OPT__` enabled by the argument; earlier invocation not listed | `GH-pp-events-chain.sft.c[pp]` |
| `__pragma`: top level, in a macro, in an argument | `GH-pp-events-ms.sft.cpp` |
| computed `#include`, `#line`, `--preinclude` | probes only (`p/probes/f2.c`, `f3.c`), no suite test |

## Your three additions
1. Invariant in `macro.c`'s comment, `macro.h`, `ext_intf.rst`; the argument is in `p/table-TP.md`.
2. Reverse channel: the shapes are in the table (probed with gcc 15, clang 21, EDG) and `ext_intf.rst` has "What the
   events do not show". The condition stated: a difference arises only where the preprocessor looks at the macro's
   expansion again (while another invocation's arguments or a built-in's operand are expanded, or in a directive).
   That "only" is my reasoning [I]; Audit P should attack it. For cerastes: on EDG's records, `#define W
   ID(F ANN(1) (1))` gives ANN the parent W, so a rule "no function-like ancestor" would miss it.
3. Memory: about 56 bytes per invocation of the largest outermost expansion, freed for reuse after it.
   `bits/stdc++.h`: no difference (408 to 410 MB either way). 262,000 invocations in one expansion: 168 to 185 MB.

## Limits
- Entry positions are those of the source line in the stock configuration.
- `macro_name` and positions identify a macro; there is no IL `a_macro` pointer in an entry.
- Not tried: modules or header units; a PCH test in the suite.
- The full EDG suites are not run here (edg-fork-m's at the assembled tip); `lexical.h`'s struct grew by one word.

**Next:** Part U when you say Audit P is under way.
