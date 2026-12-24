// expect: rejected cerastes-unsupported_declaration @ L20
// mode: c23, c++20
// twin: tests/memory/static_local_ext_same_type_struct.c
// Pins: record 0076 item 19 (question 823): a structure whose one member is an array is not a structure with one scalar leaf: the address of `a[1]` comes back under the local's own type
// Pre-registered from record 0076 item 19 (question 823) before this program was run; an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>

struct row
{
  int a[2];
};

struct row* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

struct row* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct row s;  // <- here
  return &s;
}

int use(void)
{
  struct row* p = get();
  struct row* q = where();
  int* a = &q->a[1];
  int* b = &p->a[0];
  *a = 3;
  *b = 5;
  CERASTES_CHECK(*a == 3);
  return *a;
}
