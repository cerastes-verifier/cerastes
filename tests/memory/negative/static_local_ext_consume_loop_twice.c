// expect: error permission @ L41
// mode: c23, c++20
// twin: tests/memory/static_local_ext_consume_loop.c
// Pins: record 0076 item 8: inside the loop too the deleted object cannot be deleted again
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

void use(int k)
    CERASTES_REQUIRES(0 <= k && k <= 100)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k)
  {
    struct obj* p = obj_new();
    p->v = i;
    obj_delete(p);
    obj_delete(p);  // <- here
    i = i + 1;
  }
}
