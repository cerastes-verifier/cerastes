// expect: error postcondition @ L25
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_static_local.c
// Pins: `k.x + k.y` is 3, not 4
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
    CERASTES_ENSURES(r, r == 4)
{
  static const struct point k = {1, 2};
  return k.x + get(&k.y);  // <- here
}

int main(void)
{
  int a = holder();
  int b = holder();
  CERASTES_CHECK(a == b);
  return a - b;
}
