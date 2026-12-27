// expect: rejected attr_redeclaration_mismatch @ L12
// mode: c23, c++20
// twin: tests/memory/fnptr_typedef_redeclared_equal.c
// Pins: record 0076 item 12, the amendment of 2026-12-26 (question 744, rule 4): the plain declaration first, then the contract type: EDG's #3607 at the second (before, its contract was silently not read)
#include <cerastes.h>
#include <stddef.h>

typedef int first_fn(int x)
    CERASTES_REQUIRES(x > 0)
    CERASTES_ENSURES(r, r > 0);
typedef int (*FP)(int x);
typedef first_fn *FP;  // <- here

int f(FP p)
    CERASTES_REQUIRES(p != NULL)
{
  int r = p(-5);
  CERASTES_CHECK(r > 0);
  return r;
}
