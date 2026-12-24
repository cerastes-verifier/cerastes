// expect: error check @ L39
// mode: c23, c++20
// twin: tests/memory/static_local_ext_stays.c
// Pins: the twin of static_local_ext_stays: the write through the result of `get` does not reach `n`, whose address never left
// Pre-registered from record 0076 item 19 as Part S2 rewrites it, before its code; an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct pair
{
  int a;
  int b;
};

int* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

void tick(void)
    CERASTES_ENSURES(1 == 1);

int where(int i)
    CERASTES_REQUIRES(0 <= i && i < 4)
{
  static struct pair s;
  static int n;
  static int buf[4];
  tick();
  int* g = get();
  n = 3;
  *(&s.a) = 3;
  (&s)->b = 4;
  buf[i] = 3;
  *g = 5;
  if (g == &n || g == &s.a)
  {
    abort();
  }
  CERASTES_CHECK(n == 5);
  CERASTES_CHECK(s.a == 3 && s.b == 4);
  CERASTES_CHECK(buf[i] == 3);
  int seen = n;
  return seen + buf[i];
}
