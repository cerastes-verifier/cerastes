// An implementer that reads, under a type that owns. Verifies.
// A type over a pointer it owns (K2), one it reads (K3) and one that consumes a heap block (K4).
#include <cerastes.h>
#include <stdlib.h>

void f_inc(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= *p && *p <= 100)
    CERASTES_ENSURES(cerastes_owns(*p) && *p == cerastes_old(*p) + 1)
{
  *p = *p + 1;
}

void f_set(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == 7)
{
  *p = 7;
}

void f_peek(int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(cerastes_reads(*p))
{
}

void fnptr_ext_k2(int *p, int fp)
    CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= *p && *p <= 100)
    CERASTES_ENSURES(cerastes_owns(*p) && 0 <= *p && *p <= 200);

void fnptr_call_k2(int *p, int fp)
    CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= *p && *p <= 100)
    CERASTES_REQUIRES(fp != 0)
    CERASTES_ENSURES(cerastes_owns(*p) && 0 <= *p && *p <= 200)
{
  if (fp == 1) {
    f_inc(p);
    return;
  }
  if (fp == 2) {
    f_set(p);
    return;
  }
  if (fp == 7) {
    f_peek(p);
    return;
  }
  fnptr_ext_k2(p, fp);
}

void caller2(int fp, int *p)
    CERASTES_REQUIRES(fp != 0)
    CERASTES_REQUIRES(cerastes_owns(*p) && *p == 5)
    CERASTES_ENSURES(cerastes_owns(*p) && *p <= 200)
{
  fnptr_call_k2(p, fp);
}

int f_get(int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

int f_abs(int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r >= *p)
{
  return *p < 0 ? 0 : *p;
}

int fnptr_ext_k3(int *p, int fp)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r >= *p);

int fnptr_call_k3(int *p, int fp)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_REQUIRES(fp != 0)
    CERASTES_ENSURES(r, cerastes_reads(*p) && r >= *p)
{
  if (fp == 3) {
    return f_get(p);
  }
  if (fp == 4) {
    return f_abs(p);
  }
  return fnptr_ext_k3(p, fp);
}

int caller3(int fp, int *p)
    CERASTES_REQUIRES(fp != 0)
    CERASTES_REQUIRES(cerastes_owns(*p) && *p == 5)
    CERASTES_ENSURES(r, cerastes_owns(*p) && *p == 5 && r >= 5)
{
  return fnptr_call_k3(p, fp);
}

void f_free(int *p)
    CERASTES_REQUIRES(cerastes_owns_block(p))
{
  free(p);
}

void fnptr_ext_k4(int *p, int fp)
    CERASTES_REQUIRES(cerastes_owns_block(p));

void fnptr_call_k4(int *p, int fp)
    CERASTES_REQUIRES(cerastes_owns_block(p))
    CERASTES_REQUIRES(fp != 0)
{
  if (fp == 5) {
    f_free(p);
    return;
  }
  fnptr_ext_k4(p, fp);
}

void caller4(int fp)
    CERASTES_REQUIRES(fp != 0)
{
  int *q = (int *)malloc(sizeof(int));
  if (q == NULL) {
    abort();
  }
  *q = 1;
  fnptr_call_k4(q, fp);
}
