// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8: the same beside two `static` locals, one of the type of the object given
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

int spares(void)
{
  static struct obj spare;
  if (spare.v < 100)
  {
    ++spare.v;
  }
  return spare.v;
}

void use(struct obj* p)
    CERASTES_REQUIRES(cerastes_owns(*p))
{
  obj_delete(p);
}
