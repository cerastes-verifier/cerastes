// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 9: a global structure with function-pointer members: the initializer leaves are conversion sites and known; an uninitialized one is zero; copy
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
  int (*up)(int);
  int (*down)(int);
  int k;
};

static struct ops table = {inc, &dec, 1};
static struct ops empty;

int main(void)
{
  CERASTES_CHECK(table.up == inc && table.down == dec);
  CERASTES_CHECK(empty.up == NULL && empty.down == NULL);
  int r = table.up(1) > 0;
  r += table.down(1) > 0;
  empty = table;
  r += empty.up(1) > 0;
  return r + table.k > 4;
}
