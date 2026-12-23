// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8: an `owning` leaf of a nested structure of a `static` local beside a declared-only function
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct In
{
  int* q CERASTES_OWNING;
};

struct Out
{
  struct In in;
  int n;
};

void fire(void)
    CERASTES_ENSURES(true);

int next(void)
{
  static struct Out s;
  if (s.in.q == NULL)
  {
    s.in.q = (int*)malloc(sizeof(int));
    if (s.in.q == NULL)
    {
      return -1;
    }
  }
  *s.in.q = 1;
  fire();
  if (s.in.q != NULL)
  {
    *s.in.q = 2;
  }
  return 0;
}
