// expect: error permission @ L26
// mode: c23, c++20
// twin: tests/memory/range_struct_owns.c
// Pins: record 0081 item 4 (order D), Audit D's S1: a call that may pass more structures than the array holds (a symbolic count), then a division by zero on the same path. Only the call is reported: its failed marked row ends the path, so the division's error comes once the call is mended. Over cells the same program prints both (range_later_error_cells.c)
// Pre-registered from record 0081 item 4, before its first run
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

void touch(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  (void)p;
  (void)n;
}

int two_mistakes(int n, int z)
    CERASTES_REQUIRES(0 <= n)
{
  struct P v[2] = {{1, 2}, {3, 4}};
  touch(v, n);   // <- here: n may be 3
  return 1 / z;  // <- second: z may be 0
}
