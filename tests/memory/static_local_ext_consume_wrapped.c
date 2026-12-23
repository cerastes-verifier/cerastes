// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8: a function with a body that gives the object to the declared-only destructor, and its caller, beside a counter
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

void destroy(struct obj* p)
    CERASTES_REQUIRES(cerastes_owns(*p))
{
  obj_delete(p);
}

void use(struct obj* p)
    CERASTES_REQUIRES(cerastes_owns(*p))
{
  destroy(p);
}
