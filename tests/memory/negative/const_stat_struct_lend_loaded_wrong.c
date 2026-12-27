// expect: error check @ L30
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_lend_loaded.c
// Pins: after the lend of the loaded pointer the holder claims the result 1
// Expected from record 0078 item 5 (S15), before any run of the file
#include <cerastes.h>
#include <stddef.h>

struct triple {
  int m0;
  int m1;
  int m2;
};

static const struct triple A = {1, 2, 3};

static int touch(const struct triple *p)
    CERASTES_REQUIRES(cerastes_live(p))
    CERASTES_ENSURES(r, cerastes_live(p) && r == 0)
{
  return p == NULL;
}

void holder(const struct triple *const *pp)
    CERASTES_REQUIRES(cerastes_reads(*pp) && cerastes_live(*pp))
    CERASTES_ENSURES(cerastes_reads(*pp) && cerastes_live(*pp))
{
  int v = A.m0;
  int w = touch(*pp);
  CERASTES_CHECK(w == 1);  // <- here
  if (w != 0 || v != 1) {
    return;
  }
}

int main(void)
{
  const struct triple a = {1, 2, 3};
  const struct triple *q = &a;
  holder(&q);
  return 0;
}
