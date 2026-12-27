// expect: rejected cerastes-unsupported_expression @ L10
// c-only: variable length arrays are C
// twin: tests/scalar/sizeof_value.c
// Pins: record 0020, question 1607 does not concern C: the language evaluates the bound (GCC 16 and clang 21 both run `n++`), and the outcome is that of the `sizeof` of a variable length array, one report
#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
{
  (void)sizeof(int[n++]);  // <- here
  return n;
}
