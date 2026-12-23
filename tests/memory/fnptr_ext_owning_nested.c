// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8: an `owning` leaf of a nested structure of a `static` local beside a call through a pointer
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

int next(int (*f)(int))
    CERASTES_REQUIRES(f != NULL)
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
  f(1);
  if (s.in.q != NULL)
  {
    *s.in.q = 2;
  }
  return 0;
}
