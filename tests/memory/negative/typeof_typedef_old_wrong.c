// expect: error permission @ L19
// expect: error postcondition @ L37
// c-only: `__typeof__` keeps a qualifier in C only
// twin: tests/memory/typeof_typedef_old.c
// Pins: record 0084 C7 (Audit T, B1), the must-fail side: a `const` object written with `const` is not owned, so a callee that needs to own it is refused; `__typeof__` of a place without a qualifier keeps its value and its `cerastes_old`
#include <cerastes.h>

int set(const int* p)
    CERASTES_REQUIRES(cerastes_owns(*p) && *p == 5)
    CERASTES_ENSURES(r, cerastes_owns(*p) && *p == 6 && r == 6)
{
  *(int*)p = *p + 1;
  return *p;
}
int of_a_written_const(void)
    CERASTES_ENSURES(r, r == 6)
{
  const int x = 5;
  set(&x);  // <- here
  return x;
}

int* gp;
typedef __typeof__(*gp) Local;
int set_local(Local* p)
    CERASTES_REQUIRES(cerastes_owns(*p) && *p == 5)
    CERASTES_ENSURES(r, cerastes_owns(*p) && *p == cerastes_old(*p) + 1 && r == 6)
{
  *p = *p + 1;
  return *p;
}
int of_a_local(void)
    CERASTES_ENSURES(r, r == 5)
{
  Local x = 5;
  set_local(&x);
  return x;  // <- here
}
