// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8: a `static` structure with an `owning` member beside a declared-only function
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct S
{
  int* q CERASTES_OWNING;
  int n;
};

void fire(void)
    CERASTES_ENSURES(true);

int next(void)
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
  fire();
  if (s.q != NULL)
  {
    *s.q = 2;
  }
  return 0;
}
