// expect: verified
// expect: native-ok
// mode: c23
// c-only: an exact-fit string initializer is C only (C++ [dcl.init.string]: too many initializers)
// Pins: C only: const char X[3] = "abc" is an exact fit (no terminator cell): valid C, X is not a string; its three bytes read back (the native build gets the braced list of the same bytes: see the correction line)
// Pre-registered from record 0075 item 11 (b) (Part C2), before any run: verifies in C
// Corrected after its first run (question 160): the first run's header check wanted `native-ok` of a positive under tests/memory/; GCC 15's -Wunterminated-string-initialization (-Wextra) refuses the string form natively and cerastes refuses `__attribute__((nonstring))` (unrecognized_attribute), so the native build gets the same three bytes as a braced list ('a', 'b', 'c') in the #else of #ifdef __CERASTES__; the verified program is unchanged
#include <cerastes.h>
#include <stddef.h>
#ifdef __CERASTES__
static const char X[3] = "abc";
#else
static const char X[3] = {'a', 'b', 'c'};
#endif

int last(void)
    CERASTES_ENSURES(r, r == 99)
{
  return X[2];
}

int main(void)
{
  int a = last();
  CERASTES_CHECK(a == 99 && X[0] == 97);
  (void)a;
  return 0;
}
