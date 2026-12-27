// expect: error precondition @ L25
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_scale.c
// Pins: 101 is over `cfg.limit`, which is 100
// Pre-registered from record 0078 item 5 (Part G2), before any run of the file
#include <cerastes.h>
#include <stddef.h>

struct config {
  int scale;
  int limit;
};

static const struct config cfg = {3, 100};

int scaled(int x)
    CERASTES_REQUIRES(0 <= x && x <= cfg.limit)
    CERASTES_ENSURES(r, r == x * cfg.scale)
{
  return x * cfg.scale;
}

int main(void)
{
  int v = scaled(101);  // <- here
  int w = scaled(cfg.limit);
  CERASTES_CHECK(w == 300);
  return (v - 12) + (w - 300);
}
