// expect: rejected cerastes-unsupported_expression @ L13
// mode: c23
// c-only: the C front end folds the pointer form; C++ does not fold a non-constexpr const array
// twin: tests/memory/const_array_global_int.c
// Pins: C only: *(K + 1) is the front end's folded read of a const array in a pointer form: refused (rule E covers only K[c]); in C++ the same expression is an ordinary pointer-arithmetic read, so the pin is C only
// Pre-registered from record 0075 item 11 (d) (Part C2), before any run: rejected cerastes-unsupported_expression at the read
#include <cerastes.h>
#include <stddef.h>
static const int K[3] = {1, 2, 3};

int f(void)
{
  return *(K + 1);  // <- here
}
