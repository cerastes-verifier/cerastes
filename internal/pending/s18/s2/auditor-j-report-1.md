# Audit J, first round (points 1, 3, 4): PASS

Tree join1-wt = dc07424a39, binary frozen/join1. No unsoundness found, no lost refusal, nothing fails closed that did not before.

## Findings (none blocks)
- J-1 (should fix, test): the new pin (fork 0037) opens a path into Part H's `added_noreturn` (encode.cpp, "added_noreturn"/"noreturn_writings") that ended in exit 3 before:
  header `void f(void);`, .c file `_Noreturn void g(void), f(void);`. It refuses correctly (probes/nr, probes/mix/nr1), but no test pins it. A must-fail test beside
  tests/memory/negative/own_text_noreturn_added.c is owed (second declarator; `_Noreturn` and the GNU attribute).
- J-2 (should fix, text): internal/notes/m8.md:1148 says "`_Noreturn void g(int x), f(int x);` ends in exit 3 ... cause not determined": untrue with the joined pin.
- J-3 (should fix before the check, planned in join-plan step 2): scripts/check.sh:210-211 still has 5867/1841; this tree has 5887/1887.
- J-4 (note): three walks skip the expression of a constant that carries a name (`c->expr != nullptr && !named`: encode.cpp:12381, 13891, 26748). Their comment's reason ("a named constant's is
  written elsewhere") is no longer true of the new pin: a copy of an enumerator may hold a name AND its own expression (fork 0044). No accepted program found: 18 programs (probes/n2) over
  `?:`, comma, `_Generic`, `__builtin_choose_expr`, `__extension__`, `()`, unary plus, both languages, are refused, by the walk or by an earlier gate. M8/M5 should not accept `_Generic` or an enumeration-typed `?:`
  in a contract before these three guards ask `is_enumerator`-by-list instead of the name.
## Evidence: see out/*.txt, scripts newtests.py, diffbins.py, ppdiff.py, sil.py, one.sh, v.sh.
- Counts: newtests hb.lst 210 runs (136 rejected at the expected lines), s18.lst 401 runs (175 rejected at the expected lines), 0 departures; Silicon: 38 + 96 error runs and half B's 36 verified runs, 0 departures.
- u2 against join1, raw refusal text: 9,961 runs (pairs 182, hr2 549, h2r4 hand sets 776, h2r4 generators 1,399 + 7,055), 0 differences. genv.py and hr2 gen3.py need inputs that were not kept: not run.
- Annotated and erased preprocessor output, 801 files: equal but for tests/annotations/warnings/pop_macro_redefined.c (fork 0045).
- 5,600 fuzz programs (8 fuzzers, seed 4242; the helper headers hd.h/hi.h rewritten by me): the 30 that the oracle flags open the header in none of EDG, gcc, clang.
- 2033: l 93, l3 418 (C++; its C half had P_PID undefined and counts for nothing), l4 418 (C), l5 89, fa 42 = 1,060 programs, 0 accepted. Many are refused by an older gate, not by the enumerator rule.
