// expect: rejected cerastes-config_macro_read @ L9
// expect: native-ok
// mode: c23, c++20
// twin: tests/scalar/config_own_macro_ifdef.c
// Pins: group H (Audit A's B3, question 675; record 0011 item 4): `DBL_SNAN` is a public name of C23's <float.h> that clang's header defines and gcc's glibc-era header may not (the C23 signalling-NaN macros `FLT_SNAN`, `DBL_SNAN`, `LDBL_SNAN` and the decimal-float family), so a program that tests it takes the branch of the compiler that reads it: a direct read of a listed name, refused at the `#ifdef` line in both modes and on every platform (the list is the same everywhere)
// Pre-registered from record 0011 item 4 (the c5 build), before any run on c5: one error at the `#ifdef DBL_SNAN` line, the direct read; `native-ok` because both compilers accept the file. The test-mutator confirms the line on c5 (question 160).
#include <cerastes.h>
#include <float.h>
#ifdef DBL_SNAN
#define HAS_SNAN 1
#else
#define HAS_SNAN 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return HAS_SNAN;
}
