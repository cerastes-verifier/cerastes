// expect: rejected cerastes-unsupported_declaration @ L27
// mode: c23, c++20
// twin: tests/memory/static_local_ext_nested_leaf.c
// Pins: record 0076 item 19, "The leaf case asks for one type" (question 821, the owner's (a)): a leaf of another type in a NESTED structure (`long m` beside the `int` leaves) refuses the local too: the address of that leaf, or of the inner structure, can come back as the `int*`
// Pre-registered before the code of question 821 (session 6); an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>

struct inner
{
  int n;
  long m;
};

struct st
{
  struct inner in;
  int k;
};

int* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

struct st* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct st s;  // <- here
  return &s;
}

int use(void)
{
  int* a = get();
  *a = 1;
  struct st* q = where();
  q->in.m = 2;
  CERASTES_CHECK(*a == 1);
  return 0;
}
