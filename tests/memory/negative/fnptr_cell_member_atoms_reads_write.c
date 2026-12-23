// expect: error permission @ L29
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_member_atoms.c
// Pins: record 0076 item 9: a write of the member under `reads` alone: `permission`
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}

struct ops {
  int (*cb)(int);
  int k;
};

void install(struct ops *s)
    CERASTES_REQUIRES(cerastes_reads(s->cb))
    CERASTES_ENSURES(cerastes_reads(s->cb))
{
  s->cb = inc;  // <- here
}

int use(int x)
{
  struct ops a = {dec, 0};
  install(&a);
  return a.k + x * 0;
}
