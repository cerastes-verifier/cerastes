#include <cerastes.h>
#include <stddef.h>

struct B {
  int a[4];
  int b[4];
};

// keeps a share of its cell and gives the liveness cell back
void keep_slot(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

int f(const struct B *s)
    CERASTES_REQUIRES(cerastes_reads(*s))
{
  int a = s->a[2];
  int t = 0;
  int i = 0;
  keep_slot(&s->a[1]);
  CERASTES_INVARIANT(0 <= i && i <= 4 && 0 <= t && t <= i && a == s->a[2]) CERASTES_DECREASES(4 - i) while (i < 4) {
    if (s->a[i] == s->b[i]) {
      t++;
    }
    CERASTES_CHECK(a == s->a[2]);
    i++;
  }
  CERASTES_CHECK(a == s->a[2]);
  return t;
}
