// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: M4.5e1f item 6, an element atom (`reads(p[k])`) with a structure's array member, held by a loop
// Pre-registered from record 0081 item 6 before its first run
#include <cerastes.h>
#include <stddef.h>

struct W {
  int a[3];
  int n;
};

// keeps a share of its cell and gives the liveness cell back
void keep_slot(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

int f(const struct W *p, int k)
    CERASTES_REQUIRES(cerastes_reads(p[k]) && 0 <= k && k < 1000)
{
  [[maybe_unused]] int a = p[k].a[2];
  int s = 0;
  int i = 0;
  keep_slot(&p[k].a[1]);
  CERASTES_INVARIANT(0 <= i && i <= 3 && 0 <= s && s <= i && 0 <= k) CERASTES_DECREASES(3 - i) while (i < 3) {
    if (p[k].a[i] == p[k].n) {
      s++;
    }
    CERASTES_CHECK(a == p[k].a[2]);
    i++;
  }
  CERASTES_CHECK(a == p[k].a[2]);
  return s;
}
