// expect: rejected attr_redeclaration_mismatch @ L12
// expect: native-ok
// mode: c23, c++20
// twin: tests/memory/fnptr_typedef_redeclared_equal.c
// Pins: record 0076 item 12, the amendment of 2026-12-26 (question 744, rule 4): a pointer typedef declared twice, once with a contract type and once plain, is EDG's #3607 at the second declaration, whichever comes first
#include <cerastes.h>
#include <stddef.h>
typedef int first_fn(int x)
    CERASTES_REQUIRES(x > 0)
    CERASTES_ENSURES(r, r > 0);
typedef first_fn *FP;
typedef int (*FP)(int x);

static int same(int x)
    CERASTES_REQUIRES(x > 0)
    CERASTES_ENSURES(r, r > 0)
{
  return x;
}

static int f(FP p)
    CERASTES_REQUIRES(p != NULL)
    CERASTES_ENSURES(r, r > 0)
{
  return p(5);
}

int use(void)
{
  int r = f(same);
  CERASTES_CHECK(r > 0);
  return r;
}
