// expect: error permission @ L37
// mode: c23, c++20
// twin: tests/memory/static_local_ext_owning_nested.c
// Pins: record 0076 item 8: a write into the block the leaf held before a declared-only function
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct In
{
  int* q CERASTES_OWNING;
};

struct Out
{
  struct In in;
  int n;
};

void fire(void)
    CERASTES_ENSURES(true);

int next(void)
{
  static struct Out s;
  if (s.in.q == NULL)
  {
    s.in.q = (int*)malloc(sizeof(int));
    if (s.in.q == NULL)
    {
      return -1;
    }
  }
  *s.in.q = 1;
  int* t = s.in.q;
  fire();
  *t = 3;  // <- here
  if (s.in.q != NULL)
  {
    *s.in.q = 2;
  }
  return 0;
}
