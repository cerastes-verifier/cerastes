// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 7: a frozen local array of `const` pointers to globals and null: the values are known and the pointee is written through one
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

static int x = 3;
static int y = 4;

static int get(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

int main(void)
{
  int *const q[3] = {&x, &y};
  int *p0 = q[0];
  int *p1 = q[1];
  int *p2 = q[2];
  CERASTES_CHECK(p0 == &x && p1 == &y && p2 == NULL);
  int i = 1;
  *q[i] = 40;
  int a = get(q[1]);
  CERASTES_CHECK(a == 40 && y == 40 && x == 3);
  return (a - 40) + (x - 3) + (p0 != &x) + (p1 != &y) + (p2 != NULL);
}
