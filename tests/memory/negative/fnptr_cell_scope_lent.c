// expect: error lifetime @ L35
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_struct_nested.c
// Pins: record 0076 item 9: a share of a nested member's cell of a local lent to a function that keeps it: the address may still be in use when the local's lifetime ends
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

typedef int unop_fn(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

struct ops {
  int (*cb)(int);
  int k;
};

struct outer {
  int n;
  struct ops in;
};

// Another unit defines it: it keeps the share it is given.
void keep(unop_fn **p)
    CERASTES_REQUIRES(cerastes_reads(*p));

int use(int x)
{
  struct outer c = {1, {inc, 0}};
  keep(&c.in.cb);
  return x;  // <- here
}
