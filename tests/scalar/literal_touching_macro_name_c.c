// expect: verified
// expect: native-ok
// c-only: C has no literal suffix, so the three read `"k"__sep` alike as two tokens
// Pins: question 2029: in C a literal that touches a macro's name stays accepted, with the value of gcc 16 and clang 21, and so does prose with two apostrophes in an `#if 0` group (refused in C++: negative/reject_literal_touching_prose.cpp). The twin: negative/literal_touching_macro_name_c_wrong.c
#include <cerastes.h>

#if 0
it's the caller's
#endif

#define __sep , 7,
#define OTHER(a, b, ...) b
#define PICK(...) OTHER(__VA_ARGS__, 3, 0)

int of_a_program_macro(void)
    CERASTES_ENSURES(r, r == 7)
{
  return PICK("k"__sep);
}
