// expect: error permission @ L32
// expect: error permission @ L39
// mode: c23, c++20
// twin: tests/memory/const_arr_loop_calls_holder.c
// Pins: a callee keeps a share of a `static const` array, of one member or of the liveness alone, and the same function then calls a holder of the array: the call reports it
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

static const struct P T[3] = {{1, 2}, {3, 4}, {5, 6}};

// Another unit defines them: each keeps the share it is given.
void keep(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p));
void watch(const int *p)
    CERASTES_REQUIRES(cerastes_live(p));

static int at(int i)
    CERASTES_REQUIRES(0 <= i && i < 3)
    CERASTES_ENSURES(r, r == T[i].x)
{
  return T[i].x;
}

int part(void)
{
  keep(&T[1].x);
  int r = at(0);  // <- here
  return r;
}

int alive(void)
{
  watch(&T[1].x);
  int r = at(0);  // <- here
  return r;
}
