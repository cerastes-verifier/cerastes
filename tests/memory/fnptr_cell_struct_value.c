// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 9: a structure with a function-pointer member by value as a parameter and as a result; the contracts compare the member with null (NOTE: the result is a structure, not a function pointer, so Part C)
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

struct ops {
  int (*cb)(int);
  int k;
};

static int run(struct ops s)
    CERASTES_REQUIRES(s.cb != NULL)
{
  return s.cb(s.k);
}

static struct ops make(void)
    CERASTES_ENSURES(r, r.cb != NULL)
{
  struct ops o = {inc, 1};
  return o;
}

int use(void)
{
  struct ops o = make();
  return run(o) > 0;
}
