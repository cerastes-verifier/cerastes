// expect: rejected cerastes-unsupported_declaration @ L21
// mode: c23, c++20
// twin: tests/memory/static_local_ext_same_type_struct.c
// Pins: record 0076 item 19 (question 823): the same through a function type: `fnptr_ext_<k>` carries the local's atom and has the output of the local's own type
// Pre-registered from record 0076 item 19 (question 823) before this program was run; an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>

struct point
{
  int x;
  int y;
};

typedef struct point* getter_t(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

struct point* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct point s;  // <- here
  return &s;
}

int use(getter_t* g)
    CERASTES_REQUIRES(g != NULL)
{
  struct point* p = g();
  struct point* q = where();
  int* a = &q->y;
  int* b = &p->x;
  *a = 3;
  *b = 5;
  CERASTES_CHECK(*a == 3);
  return *a;
}
