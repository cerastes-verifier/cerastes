// expect: rejected cerastes-unsupported_declaration @ L21
// mode: c23, c++20
// twin: tests/memory/static_local_ext_same_type_struct.c
// Pins: record 0076 item 19 (question 823): `live` alike: the result of `get` may be the address of `y` under the local's own type, so `&p->x` may be `&q->y`
// Pre-registered from record 0076 item 19 (question 823) before this program was run; an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>

struct point
{
  int x;
  int y;
};

struct point* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_live(r));

struct point* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct point s;  // <- here
  return &s;
}

int use(void)
{
  struct point* p = get();
  struct point* q = where();
  int* a = &q->y;
  int* b = &p->x;
  CERASTES_CHECK(a != b);
  return a != b;
}
