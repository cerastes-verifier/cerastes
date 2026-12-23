// expect: error permission @ L29
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_freed.c
// Pins: record 0076 item 9: the member read after `free`: the cell goes with its block
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

struct ops {
  int (*cb)(int);
  int k;
};

int use(void)
{
  struct ops *s = (struct ops *)malloc(sizeof(struct ops));
  if (s == NULL) {
    return 0;
  }
  s->cb = inc;
  free(s);
  return s->cb != NULL;  // <- here
}
