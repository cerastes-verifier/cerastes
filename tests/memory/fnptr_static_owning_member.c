// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8 (was a pin of the refusal): a `static` structure with an `owning` member, which the function does not touch
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct S
{
  CERASTES_OWNING int* q;
  int n;
};

int keep(void)
{
  static struct S s;
  s.n = 1;
  return s.n;
}

int use(int (*f)(int))
    CERASTES_REQUIRES(f != NULL)
{
  return f(1);
}
