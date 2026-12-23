// expect: error permission @ L27
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_member_address.c
// Pins: record 0076 item 9: the member cell of a structure local goes with its scope: a call through a pointer to the structure after the block fails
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
};

int use(int x)
{
  struct ops a = {inc};
  struct ops *p = &a;
  {
    struct ops b = {inc};
    p = &b;
  }
  return p->cb(x);  // <- here
}
