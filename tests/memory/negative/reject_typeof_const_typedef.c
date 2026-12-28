// expect: rejected cerastes-unsupported_expression @ L14
// expect: rejected cerastes-unsupported_expression @ L30
// expect: rejected cerastes-unsupported_expression @ L40
// expect: rejected cerastes-unsupported_expression @ L52
// expect: rejected cerastes-unsupported_expression @ L59
// c-only: `__typeof__` keeps a qualifier in C only
// twin: tests/memory/typeof_typedef_old.c
// Pins: record 0084 C7 "In C, `__typeof__` keeps the qualifiers" (Audit T, B1): the program's own typeref of a `const` place is refused although a `cerastes_old` stands over an object of that type, in the callee's contract, at file scope, written by hand as
// `cerastes_old_`'s cast, or on a parameter; and without any `cerastes_old`. Each was verified before with the value of the object ignored as `const` (the binaries crash or return another value)
#include <cerastes.h>

const int* gp;

typedef __typeof__(*gp) Local;  // <- here
int set(Local* p)
    CERASTES_REQUIRES(cerastes_owns(*p) && *p == 5)
    CERASTES_ENSURES(r, cerastes_owns(*p) && *p == cerastes_old(*p) + 1 && r == 6)
{
  *(int*)p = *p + 1;
  return *p;
}
int of_a_local(void)
    CERASTES_ENSURES(r, r == 6)
{
  Local x = 5;
  set(&x);
  return x;
}

typedef __typeof__(*gp) File;  // <- here
File gx = 5;
int of_a_file_scope_object(void)
    CERASTES_REQUIRES(cerastes_owns(gx) && gx == 5)
    CERASTES_ENSURES(r, cerastes_owns(gx) && gx == cerastes_old(gx) + 1 && r == 6)
{
  *(int*)&gx = gx + 1;
  return gx;
}

typedef __typeof__(*gp)* Written;  // <- here
int gx0 = 0;
int g(void) CERASTES_REQUIRES(cerastes_reads(gx0)) CERASTES_ENSURES(r, cerastes_reads(gx0) && r == *(Written)cerastes_old_(&gx0)) { return gx0; }
int of_a_hand_written_cast(void)
    CERASTES_ENSURES(r, r == 6)
{
  __typeof__(*(Written)0) x = 5;
  int* q = (int*)&x;
  *q = 6;
  return x;
}

int of_a_parameter(__typeof__(*gp)* p)  // <- here
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == cerastes_old(*p))
{
  return *p;
}

typedef __typeof__(*gp) Plain;  // <- here
int of_a_typeof_without_old(void)
    CERASTES_ENSURES(r, r == 5)
{
  Plain x = 5;
  return x;
}
