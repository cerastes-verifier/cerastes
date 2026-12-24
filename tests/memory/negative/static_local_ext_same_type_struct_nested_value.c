// expect: error check @ L35
// mode: c23, c++20
// twin: tests/memory/static_local_ext_same_type_struct_nested.c
// Pins: record 0076 items 8 and 19: the result of `get` may be `s` (a structure with one scalar leaf a level down), so the value written through `q` is not known after the write through `p`
// Pre-registered from record 0076 item 19 (question 823) before this program was run; an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>

struct inner
{
  int x;
};

struct point
{
  struct inner in;
};

struct point* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

struct point* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct point s;
  return &s;
}

int use(void)
{
  struct point* p = get();
  struct point* q = where();
  q->in.x = 3;
  p->in.x = 5;
  CERASTES_CHECK(q->in.x == 3);  // <- here
  return 0;
}
