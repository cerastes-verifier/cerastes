// expect: verified
// expect: native-ok
// c-only: `__typeof__` keeps a qualifier in C only
// Pins: record 0084 C7 (Audit T, B1), the accepted side: `__typeof__` of a place without a qualifier, with `cerastes_old` over objects of that type, in a callee's contract and at file scope; `cerastes_old` over a `const int` written with `const` by the program.
// The twin: negative/typeof_typedef_old_wrong.c
#include <cerastes.h>

int* gp;

typedef __typeof__(*gp) Local;
int set(Local* p)
    CERASTES_REQUIRES(cerastes_owns(*p) && *p == 5)
    CERASTES_ENSURES(r, cerastes_owns(*p) && *p == cerastes_old(*p) + 1 && r == 6)
{
  *p = *p + 1;
  return *p;
}
int of_a_local(void)
    CERASTES_ENSURES(r, r == 6)
{
  Local x = 5;
  set(&x);
  return x;
}

typedef __typeof__(*gp) File;
File gx = 5;
int of_a_file_scope_object(void)
    CERASTES_REQUIRES(cerastes_owns(gx) && gx == 5)
    CERASTES_ENSURES(r, cerastes_owns(gx) && gx == cerastes_old(gx) + 1 && r == 6)
{
  gx = gx + 1;
  return gx;
}

int read(const int* p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == cerastes_old(*p))
{
  return *p;
}
int of_a_written_const(void)
    CERASTES_ENSURES(r, r == 5)
{
  const int x = 5;
  return read(&x);
}
