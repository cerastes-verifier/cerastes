// expect: error permission @ L28
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_live_param.c
// Pins: a callee keeps the liveness share alone; the next call of a holder needs the whole share
// Pre-registered from record 0078 item 5 (Part G2), before any run of the file
#include <cerastes.h>
#include <stddef.h>

struct point {
  int x;
  int y;
};

static const struct point P = {3, 4};

void watch(const int *p)
    CERASTES_REQUIRES(cerastes_live(p));

int inner(void)
    CERASTES_ENSURES(r, r == 4)
{
  return P.y;
}

int main(void)
{
  watch(&P.x);
  int b = inner();  // <- here
  (void)b;
  return 0;
}
