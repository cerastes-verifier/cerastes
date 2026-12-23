// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8 (C), the accepted side: a handed-out `static` structure whose `bool`, typedef'd integer and pointer members are each a scalar leaf the cover lists
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

typedef int myint;

struct st
{
  bool b;
  myint k;
  int* p;
};

static int z;

bool* get_bool(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

myint* get_int(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

int** get_ptr(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

struct st* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct st s;
  return &s;
}

int use_bool(void)
{
  bool* a = get_bool();
  *a = true;
  struct st* q = where();
  q->b = false;
  CERASTES_CHECK(!q->b);
  return *a;
}

int use_int(void)
{
  myint* a = get_int();
  *a = 1;
  struct st* q = where();
  q->k = 2;
  CERASTES_CHECK(q->k == 2);
  return *a < 0;
}

int use_ptr(void)
{
  struct st* q = where();
  int** a = get_ptr();
  *a = NULL;
  q->p = &z;
  CERASTES_CHECK(q->p == &z);
  return *a == NULL;
}
