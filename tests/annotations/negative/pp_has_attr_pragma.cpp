// expect: rejected cerastes-preprocessor_state_change @ L17
// expect: native-ok
// mode: c++20
// verify-options: -D'X201907L(m)=_Pragma(#m)'
// twin: tests/annotations/pp_pragma_in_comment_string.c
// Pins: 0074 item 18, the preprocessor channel (Audit G4 finding 2): a piece made by the front end that no file and no list holds: `__has_cpp_attribute(nodiscard)` expands to `201907L`, and with `-D'X201907L(m)=_Pragma(#m)'` the program pastes `X201907L` and calls it around a real `#define N 2`: the piece `201907L` is a digit run with the suffix `L`; refused at the first own-file line that supplies a piece
// Pre-registered from Audit G4 (auditor-report-7.md, finding 2, probe audit-g4/q02_has_attr_pragma.cpp), before any run (the fix build g5 does not exist yet): `rejected cerastes-preprocessor_state_change` at the first use (the marked line); the edg-backend confirms the line and the form on g5, and a hand correction is possible (question 160)
#include <cerastes.h>

#define CAT(a, b) a##b
#define XCAT(a, b) CAT(a, b)
#define N 1

extern "C" int f()
    CERASTES_ENSURES(r, r == 1)
{
  CERASTES_GHOST(int g = 0 XCAT(X, __has_cpp_attribute(nodiscard))(push_macro("N")));  // <- here
#undef N
#define N 2
  CERASTES_GHOST(int h = 0 XCAT(X, __has_cpp_attribute(nodiscard))(pop_macro("N")));
  return N;
}
