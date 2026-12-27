// expect: rejected attr_redeclaration_mismatch @ L14
// mode: c23, c++20
// twin: tests/memory/fnptr_typedef_redeclared_equal.c
// Pins: record 0076 item 12, the amendment of 2026-12-26 (question 744): behind a pointer, two contract types with different contracts are EDG's #3607 at the second typedef (before, the first contract was silently kept)
// Pre-registered from record 0076 (the amendment) before the run
#include <cerastes.h>

typedef int positive_fn(int x)
    CERASTES_REQUIRES(x > 0);
typedef int negative_fn(int x)
    CERASTES_REQUIRES(x < 0);

typedef positive_fn *handler;
typedef negative_fn *handler;  // <- here

int f(void)
{
  return 0;
}
