// expect: rejected attr_redeclaration_mismatch @ L11
// mode: c23, c++20
// twin: tests/memory/fnptr_typedef_redeclared_equal.c
// Pins: record 0076 item 12, the amendment of 2026-12-26 (question 744): a contract that differs in the result of a function pointer inside a typedef's type is EDG's #3607 at the second declaration
// Pre-registered from record 0076 (the amendment) before the run
#include <cerastes.h>

typedef int step_fn(int x)
    CERASTES_REQUIRES(x > 0);
typedef step_fn *(*get_fn)(void);
typedef int (*(*get_fn)(void))(int x);  // <- here

int f(void)
{
  return 0;
}
