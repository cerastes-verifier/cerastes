// expect: rejected cerastes-preprocessor_state_change @ L12
// expect: rejected cerastes-preprocessor_state_change @ L12
// expect: rejected cerastes-preprocessor_state_change @ L13
// expect: rejected cerastes-preprocessor_state_change @ L13
// expect: native-ok
// mode: c++20
// twin: tests/annotations/pp_raw_string_harmless.cpp
// Pins: 0074 item 18, the preprocessor channel (Audit G5 finding 1): `X ## __VA_OPT__(R"x(")` is an invalid paste that EDG does NOT diagnose (no #1665 for a paste whose right operand is `__VA_OPT__`): the front end lexes the joined text again, the raw string's quote opens an ordinary string, and the `_Pragma` that sits inside the raw string (which the scan reads as string content) runs, around a real `#define N 2`; another compiler erases the ghost and never performs the paste. Refused at the first own-file line the fix names: the `_Pragma` in the raw string of the first macro (the marked `#define`)
// Pre-registered from Audit G5 (auditor-report-8.md, finding 1, probe audit-g5/s02_vaopt_raw_pragma.cpp), before any run (the fix build g6 does not exist yet): `cerastes-preprocessor_state_change` at the marked line; UNSURE [I]: if the fix reads every raw string's content as identifiers it also reports the second macro's `_Pragma` (the `#define G` line, the next line): an extra expect line; the edg-backend confirms the lines on g6 and a hand correction is possible (question 160) CORRECTED after the first run on g6 (question 160, edg-backend-p5 report 1 item 2): the build reports four errors of this one tag, two per `#define` line (the paste onto `__VA_OPT__` and the `_Pragma` in the raw string are two rules, each reported), so the expectation is the tag twice at the first `#define` (now L12, the lines shifted by the three added expect lines) and twice at the second (L13); the one-error pre-registration at the first line was the UNSURE case it named
#include <cerastes.h>

#define F(...) X ## __VA_OPT__(R"x(") _Pragma("push_macro(\"N\")") ) Q ")x")  // <- here
#define G(...) X ## __VA_OPT__(R"x(") _Pragma("pop_macro(\"N\")") ) Q ")x")
#define XR EAT(
#define Q EAT(
#define EAT(...)
#define N 1

int f()
    CERASTES_ENSURES(r, r == 1)
{
  CERASTES_GHOST(int g = (0 F(1)));
#undef N
#define N 2
  CERASTES_GHOST(int h = (0 G(1)));
  return N;
}
