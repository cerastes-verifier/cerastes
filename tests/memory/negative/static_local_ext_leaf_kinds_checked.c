// expect: error check @ L44
// expect: error check @ L54
// expect: error check @ L64
// mode: c23, c++20
// twin: tests/memory/static_local_ext_leaf_kinds.c
// Pins: record 0076 item 8: the result of each declared-only function may be the member of its kind of the handed-out `s`, so the write through `q` may change it: one row a function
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
  CERASTES_CHECK(*a);  // <- here
  return *a;
}

int use_int(void)
{
  myint* a = get_int();
  *a = 1;
  struct st* q = where();
  q->k = 2;
  CERASTES_CHECK(*a == 1);  // <- here
  return *a < 0;
}

int use_ptr(void)
{
  struct st* q = where();
  int** a = get_ptr();
  *a = NULL;
  q->p = &z;
  CERASTES_CHECK(*a == NULL);  // <- here
  return *a == NULL;
}
