// expect: rejected cerastes-unsupported_declaration @ L32
// mode: c23, c++20
// twin: tests/memory/static_local_ext_same_type_struct.c
// Pins: record 0076 item 19, "Only the result itself is listed" (question 827): a member place two steps down (`owns(r->w.in)`): the other file's `get` returns `where()` itself through a `void *` as a `struct box *`, so `r->w.in` is `s.b` and the check is false
// Pre-registered from record 0076 item 19 (question 827) before this program was run; an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>

struct pair
{
  int a;
  int b;
};

struct inner
{
  int in;
};

struct box
{
  int k;
  struct inner w;
};

struct box* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(r->w.in));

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
  int* b = &p->w.in;
  *a = 3;
  *b = 5;
  CERASTES_CHECK(*a == 3);
  return *a;
}
