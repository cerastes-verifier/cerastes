// expect: frontend-error expr_not_arithmetic_or_unscoped_enum @ L10
// mode: c++20
// twin: tests/memory/ptr_arith_sub.c
// Pins: 0065 item 2 (last sentence): i - p is not an expression of any compiler (clang and GCC refuse it) and cerastes' front end refuses it before the back end in both modes (EDG #32 in C, #2138 in C++; measured with build/e2-frozen/cerastes-fe.sh): no IL reaches the encoder. The tag differs by mode, so one file per mode
// Pre-registered from record 0065 item 2 and the front-end measurement of report 3, before any run
#include <cerastes.h>

long minus(int *p, int i)
{
  return i - p;  // <- here
}
