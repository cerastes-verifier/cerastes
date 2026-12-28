// expect: error permission @ L23
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_live_param.c
// Pins: a callee keeps the liveness share alone: the holder cannot give the block back at its `return`
// Pre-registered from record 0078 item 5 (Part G2), before any run of the file
#include <cerastes.h>
#include <stddef.h>

struct point {
  int x;
  int y;
};

static const struct point P = {3, 4};

// Another unit defines it: it keeps the liveness share it is given.
void watch(const int *p)
    CERASTES_REQUIRES(cerastes_live(p));

int holder(void)
{
  watch(&P.x);
  return 0;  // <- here
}

int main(void)
{
  return 0;
}
