// expect: rejected cerastes-unsupported_declaration @ L26
// mode: c23, c++20
// twin: tests/memory/static_local_ext_same_type_struct.c
// Pins: record 0076 item 19 (question 823): the leaves count, not the members: `struct point` has one member, a structure with two, so `s` has two addresses
// Pre-registered from record 0076 item 19 (question 823) before this program was run; an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>

struct pair
{
  int x;
  int y;
};

struct point
{
  struct pair in;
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
  int* a = &q->in.y;
  int* b = &p->in.x;
  *a = 3;
  *b = 5;
  CERASTES_CHECK(*a == 3);
  return *a;
}
