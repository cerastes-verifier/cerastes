// expect: rejected cerastes-unsupported_declaration @ L26
// mode: c23, c++20
// twin: tests/memory/static_local_ext_same_type_struct.c
// Pins: record 0076 item 19, "Only the result itself is listed" (question 827): the cover's `member(res, 0)` is never equal to a member of `s`, so `owns(r->in)` was listed and never covered: the other file's `get` returns the address of `where()->b` through a `void *` as a `struct box *`, and the check is false
// Pre-registered from record 0076 item 19 (question 827) before this program was run; an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>

struct pair
{
  int a;
  int b;
};

struct box
{
  int in;
};

struct box* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(r->in));

struct pair* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct pair s;  // <- here
  return &s;
}

int use(void)
{
  struct box* p = get();
  struct pair* q = where();
  int* a = &q->b;
  int* b = &p->in;
  *a = 3;
  *b = 5;
  CERASTES_CHECK(*a == 3);
  return *a;
}
