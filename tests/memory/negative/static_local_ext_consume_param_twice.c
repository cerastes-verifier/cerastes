// expect: error permission @ L31
// mode: c23, c++20
// twin: tests/memory/static_local_ext_consume_param.c
// Pins: record 0076 item 8: the object given for good cannot be given a second time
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
  obj_delete(p);  // <- here
}
