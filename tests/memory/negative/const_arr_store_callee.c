// expect: error permission @ L27
// expect: error permission @ L33
// mode: c23, c++20
// twin: tests/memory/const_arr_struct.c
// Pins: a callee that writes through a cast: an element of a static array and of a frozen one lent to an `owns` parameter
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

static const struct P T[2] = {{1, 2}, {3, 4}};

static void set(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  *p = 9;
}

void frozen(void)
{
  const struct P t[1] = {{1, 2}};
  set((int *)&t[0].x);  // <- here
}

int main(void)
{
  int *e = (int *)&T[1].y;
  set(e);  // <- here
  return 0;
}
