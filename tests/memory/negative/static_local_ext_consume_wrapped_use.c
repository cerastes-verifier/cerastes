// expect: error permission @ L37
// mode: c23, c++20
// twin: tests/memory/static_local_ext_consume_wrapped.c
// Pins: record 0076 item 8: the object the wrapper gave away is not written after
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
  p->v = 1;  // <- here
}
