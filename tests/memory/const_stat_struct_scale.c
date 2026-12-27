// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a contract whose well-formedness needs the values (`r == x * cfg.scale`, with `x` bounded by `cfg.limit`)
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
  int v = scaled(4);
  int w = scaled(cfg.limit);
  CERASTES_CHECK(v == 12 && w == 300);
  return (v - 12) + (w - 300);
}
