// expect: error null-dereference @ L37
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_member_address.c
// Pins: record 0076 item 9: the callee's write through `&a.cb` reaches the member: it is null after the call
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}

struct ops {
  int (*cb)(int);
  int k;
};

static void clear(int (**pp)(int))
    CERASTES_REQUIRES(cerastes_owns(*pp))
    CERASTES_ENSURES(cerastes_owns(*pp) && *pp == NULL)
{
  *pp = NULL;
}

int use(int x)
{
  struct ops a = {inc, 0};
  int r = dec(x) > 0;
  clear(&a.cb);
  return a.cb(x) > r;  // <- here
}
