// expect: error check @ L36
// mode: c23, c++20
// twin: tests/memory/static_local_ext_keeps_helpers.c
// Pins: the twin of static_local_ext_keeps_helpers: `bump` added one to `s`, which the write through the result of `get` does not reach
// Pre-registered from record 0076 item 19 as Part S2 rewrites it, before its code; an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>

static inline void bump(int* p)
    CERASTES_REQUIRES(cerastes_owns(*p) && *p < 100)
    CERASTES_ENSURES(cerastes_owns(*p) && *p == cerastes_old(*p) + 1)
{
  ++*p;
}

static void fill(int* p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 4))
    CERASTES_ENSURES(cerastes_owns_range(p, 4) && p[0] == 7)
{
  p[0] = 7;
}

int* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

void where(void)
{
  static int s;
  static int buf[4];
  int* g = get();
  s = 3;
  bump(&s);
  fill(buf);
  CERASTES_CHECK(buf[0] == 7);
  *g = 5;
  CERASTES_CHECK(s == 3);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4)
  {
    int* p = buf;
    p[i] = 3;
    ++i;
  }
}
