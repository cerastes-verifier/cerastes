// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8: a `static` structure with an `owning` member beside a call through a pointer
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct S
{
  int* q CERASTES_OWNING;
  int n;
};

int next(int (*f)(int))
    CERASTES_REQUIRES(f != NULL)
{
  static struct S s;
  if (s.q == NULL)
  {
    s.q = (int*)malloc(sizeof(int));
    if (s.q == NULL)
    {
      return -1;
    }
  }
  *s.q = 1;
  f(1);
  if (s.q != NULL)
  {
    *s.q = 2;
  }
  return 0;
}
