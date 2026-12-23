// expect: error postcondition @ L25
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_member_contract.c
// Pins: record 0076 item 9: a function that nulls the member does not keep its old value: the `ensures` comparison of two values of one type is exact
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

struct ops {
  int (*cb)(int);
  int k;
};

int drop(struct ops *s)
    CERASTES_REQUIRES(cerastes_owns(*s) && s->cb != NULL)
    CERASTES_ENSURES(r, cerastes_owns(*s) && s->cb == cerastes_old(s->cb))
{
  s->cb = NULL;
  return 0;  // <- here
}

int use(void)
{
  struct ops a = {inc, 0};
  return drop(&a);
}
