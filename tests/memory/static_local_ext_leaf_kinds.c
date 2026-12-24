// expect: rejected cerastes-unsupported_declaration @ L32
// mode: c23, c++20
// Pins: record 0076 item 19, "The leaf case asks for one type" (question 821, the owner's (a)): the leaves of the handed-out `s` are a `bool`, an `int` and a pointer, so no output of one of those types lists all of them: a function of another file may keep the address that `where` gives away and return it, or that of the first member, as an `int*` or an `int**` through a `void *`; the local is refused at its declaration
// Pre-registered before the code of question 821 (session 6); an outcome is a prediction: the expectation changed from `verified`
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
  static struct st s;  // <- here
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
