// expect: rejected cerastes-unsupported_declaration @ L21
// mode: c23, c++20
// twin: tests/memory/static_local_ext_same_type_struct.c
// Pins: record 0076 item 19 (question 823; Audit S, B1): `s` has two addresses, its own and that of `y`; the other file can return `&where()->y` through a `void *` under the local's own type, which the cover (`res == &s`) does not list. Before the fix this verified, and the binary returns 5
// Pre-registered from record 0076 item 19 (question 823) before this program was run; an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>

struct point
{
  int x;
  int y;
};

struct point* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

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
  *a = 3;
  *b = 5;
  CERASTES_CHECK(*a == 3);
  return *a;
}
