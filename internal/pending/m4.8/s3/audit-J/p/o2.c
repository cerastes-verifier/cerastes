#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct S { int a[3]; int b[3]; };
CERASTES_PURE bool nn(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE bool ng(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] < 0; }

/* the body needs one array: y - x */
int f(const int *x, const int *y, const int *w)
    CERASTES_REQUIRES(cerastes_reads(*x) && cerastes_reads(*y) && cerastes_reads_range(w, 2))
    CERASTES_REQUIRES(w[0] < 0 ? cerastes_forall(nn, w, 2) : x < y)
    CERASTES_ENSURES(cerastes_reads(*x) && cerastes_reads(*y) && cerastes_reads_range(w, 2))
{
  if (w[0] >= 0) { long d = y - x; if (d > 100000) { return 1; } }
  return 0;
}

int main(void)
{
  struct S s = {{1, 2, 3}, {4, 5, 6}};
  int w[2] = {1, 2};
  f(s.a, s.b, w); // wrong: two members, no array
  return w[0] * 0;
}

