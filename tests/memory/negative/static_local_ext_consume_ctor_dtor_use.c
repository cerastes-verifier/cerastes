// expect: error permission @ L35
// mode: c23, c++20
// twin: tests/memory/static_local_ext_consume_ctor_dtor.c
// Pins: record 0076 item 8: the object the destructor took is not written after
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
  p->v = 4;  // <- here
}
