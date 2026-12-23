// expect: error permission @ L32
// mode: c23, c++20
// twin: tests/memory/static_local_ext_owning_member.c
// Pins: record 0076 item 8: a write into the block the leaf held before a declared-only function
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct S
{
  int* q CERASTES_OWNING;
  int n;
};

void fire(void)
    CERASTES_ENSURES(true);

int next(void)
{
  static struct S s;
  if (s.q == NULL)
  {
    s.q = (int*)malloc(sizeof(int));
    if (s.q == NULL)
    {
      return -1;
    }
  }
  *s.q = 1;
  int* t = s.q;
  fire();
  *t = 3;  // <- here
  if (s.q != NULL)
  {
    *s.q = 2;
  }
  return 0;
}
