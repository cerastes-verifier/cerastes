// expect: error permission @ L42
// mode: c23, c++20
// twin: tests/memory/static_local_ext_consume_two_locals.c
// Pins: record 0076 item 8: a function cannot give away what its own `ensures` promises to return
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
    CERASTES_ENSURES(cerastes_owns(*p))
{
  obj_delete(p);
}  // <- here
