// Twin: f_up may count down, which the type forbids. Fails: the dispatcher's ensures in branch 1.
// A type whose ensures names the old value: the dispatcher's own entry value.
#include <cerastes.h>

void f_up(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && *p < 1000)
    CERASTES_ENSURES(cerastes_owns(*p) && *p <= cerastes_old(*p))
{
  if (*p > 0) {
    *p = *p - 1;
  }
}

void f_same(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == cerastes_old(*p))
{
}

void fnptr_ext_k5(int *p, int fp)
    CERASTES_REQUIRES(cerastes_owns(*p) && *p < 1000)
    CERASTES_ENSURES(cerastes_owns(*p) && *p >= cerastes_old(*p));

void fnptr_call_k5(int *p, int fp)
    CERASTES_REQUIRES(cerastes_owns(*p) && *p < 1000)
    CERASTES_REQUIRES(fp != 0)
    CERASTES_ENSURES(cerastes_owns(*p) && *p >= cerastes_old(*p))
{
  if (fp == 1) {
    f_up(p);
    return;
  }
  if (fp == 2) {
    f_same(p);
    return;
  }
  fnptr_ext_k5(p, fp);
}

void caller5(int fp, int *p)
    CERASTES_REQUIRES(fp != 0)
    CERASTES_REQUIRES(cerastes_owns(*p) && *p == 5)
    CERASTES_ENSURES(cerastes_owns(*p) && *p >= 5)
{
  fnptr_call_k5(p, fp);
}
