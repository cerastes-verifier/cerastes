// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8: a declared-only constructor and destructor beside a counter
#include <cerastes.h>
#include <stddef.h>

struct obj
{
  int v;
};

struct obj* obj_new(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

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

void use(void)
{
  struct obj* p = obj_new();
  p->v = 3;
  obj_delete(p);
}
