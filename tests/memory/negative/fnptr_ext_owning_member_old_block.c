// expect: error permission @ L30
// mode: c23, c++20
// twin: tests/memory/fnptr_ext_owning_member.c
// Pins: record 0076 item 8: a write into the block the leaf held before a call through a pointer
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct S
{
  int* q CERASTES_OWNING;
  int n;
};

int next(int (*f)(int))
    CERASTES_REQUIRES(f != NULL)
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
  f(1);
  *t = 3;  // <- here
  if (s.q != NULL)
  {
    *s.q = 2;
  }
  return 0;
}
