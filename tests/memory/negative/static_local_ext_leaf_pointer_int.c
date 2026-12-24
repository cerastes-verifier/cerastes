// expect: rejected cerastes-unsupported_declaration @ L21
// mode: c23, c++20
// twin: tests/memory/static_local_ext_nested_leaf.c
// Pins: record 0076 item 19, "The leaf case asks for one type" (question 821, the owner's (a)): a structure with a pointer leaf first and an `int` leaf beside an `int*` output: the address of the local is that of the pointer member, which the cover does not list under `int`, so the local is refused
// Pre-registered before the code of question 821 (session 6); an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>

struct st
{
  int* p;
  int n;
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
  q->p = NULL;
  CERASTES_CHECK(*a == 1);
  return 0;
}
