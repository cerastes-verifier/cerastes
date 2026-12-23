// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 10: the address of an element of a local table of callbacks is used while the table lives, after a block inside its life
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}

int use(int x)
{
  unop t[2] = {inc, dec};
  unop *p;
  {
    p = &t[1];
  }
  return (*p)(x);
}
