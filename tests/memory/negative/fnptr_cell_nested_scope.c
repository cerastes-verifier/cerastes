// expect: error permission @ L32
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_struct_nested.c
// Pins: record 0076 item 9: the cell of a nested member of a structure local goes with its scope: a call through a pointer to the structure after the block fails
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

struct outer {
  int n;
  struct ops in;
};

int use(int x)
{
  struct outer a = {1, {inc, 0}};
  struct outer *p = &a;
  {
    struct outer b = {2, {inc, 0}};
    p = &b;
  }
  return p->in.cb(x);  // <- here
}
