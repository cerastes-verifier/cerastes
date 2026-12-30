// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8: a parameter's object given for good to a declared-only function beside a counter of another type
#include <cerastes.h>
#include <stddef.h>

struct obj
{
  int v;
};

void obj_delete(struct obj* p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(true);

int counter(void)
{
  static int n = 0;
  if (n < 100)
  {
    ++n;
  }
  return n;
}

void use(struct obj* p)
    CERASTES_REQUIRES(cerastes_owns(*p))
{
  obj_delete(p);
}
