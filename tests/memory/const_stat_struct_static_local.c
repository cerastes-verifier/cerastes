// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a `static const` structure local, read by name and through the address of a member
// Pre-registered from record 0078 item 5 (Part G2), before any run of the file
#include <cerastes.h>
#include <stddef.h>

struct point {
  int x;
  int y;
};

static int get(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

int holder(void)
    CERASTES_ENSURES(r, r == 3)
{
  static const struct point k = {1, 2};
  return k.x + get(&k.y);
}

int main(void)
{
  int a = holder();
  int b = holder();
  CERASTES_CHECK(a == 3 && b == 3);
  return a - b;
}
