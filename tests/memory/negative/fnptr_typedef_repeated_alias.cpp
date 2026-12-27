// expect: rejected attr_redeclaration_mismatch @ L11
// mode: c++20
// twin: tests/memory/fnptr_typedef_redeclared_equal.c
// Pins: record 0076 item 12, the amendment of 2026-12-26 (question 744): an alias-declaration repeated with another contract behind the pointer is EDG's #3607 too
// Pre-registered from record 0076 (the amendment) before the run
#include <cerastes.h>

typedef int step_fn(int x)
    CERASTES_REQUIRES(x > 0);
using handler = step_fn *;
using handler = int (*)(int x);  // <- here

int f(void)
{
  return 0;
}
