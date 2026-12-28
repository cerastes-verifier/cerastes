// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 7: a `const` array of pointers (the address of a global, or null): the values are known, `*Q[i]` needs the pointee's permission
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

static int x = 3;
static int y = 4;
static int *const Q[3] = {&x, &y};

static int get(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

int main(void)
{
  int *p0 = Q[0];
  int *p1 = Q[1];
  int *p2 = Q[2];
  CERASTES_CHECK(p0 == &x && p1 == &y && p2 == NULL);
  int a = get(Q[1]);
  *Q[0] = 30;
  int i = 1;
  *Q[i] = 40;
  CERASTES_CHECK(a == 4 && x == 30 && y == 40);
  return (a - 4) + (x - 30) + (y - 40) + (p0 != &x) + (p1 != &y) + (p2 != NULL);
}
