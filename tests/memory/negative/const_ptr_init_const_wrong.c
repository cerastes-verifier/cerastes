// expect: error check @ L28
// expect: error check @ L35
// expect: error check @ L42
// expect: error postcondition @ L49
// mode: c23, c++20
// twin: tests/memory/const_ptr_init_const.c
// Pins: record 0078 item 11 (a): wrong values read through `const` pointers that fold to a block's address
// Pre-registered from record 0078 item 11 (Part P, draft 3 and the record's final text), before any run of the built code: check, check, check, postcondition at the marked lines
#include <cerastes.h>
#include <stddef.h>

struct S {
  int x;
  int y;
};

static const int K[3] = {1, 2, 3};
static const int N = 5;
static const struct S V = {3, 4};

static const int *const pk = K;
static const int *const pn = &N;
static const struct S *const pv = &V;

int of_array(void)
{
  int a = pk[1];
  CERASTES_CHECK(a == 3);  // <- here
  return a;
}

int of_scalar(void)
{
  int a = *pn;
  CERASTES_CHECK(a == 6);  // <- here
  return a;
}

int of_structure(void)
{
  int a = pv->y;
  CERASTES_CHECK(a == 3);  // <- here
  return a;
}

int in_contract(void)
    CERASTES_ENSURES(r, r == pk[0])
{
  return pk[1];  // <- here
}
