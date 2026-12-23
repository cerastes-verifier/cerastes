// expect: error uninitialized @ L31
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_member_heap.c
// Pins: R2: an element of a `malloc`ed structure's table read before its write
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

typedef int (*unop)(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

struct ops
{
  unop tab[2];
};

int use(void)
{
  struct ops *s = (struct ops *)malloc(sizeof(struct ops));
  if (s == NULL)
  {
    return 0;
  }
  s->tab[0] = inc;
  int r = s->tab[1] != NULL;  // <- here
  free(s);
  return r;
}
