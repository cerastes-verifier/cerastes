// expect: error permission @ L28
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_scope.c
// Pins: record 0076 item 10: the element cells of a local table go with its block: a call through the address of an element after the block fails
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}

int use(int x)
{
  unop *p;
  {
    unop t[2] = {inc, dec};
    p = &t[1];
  }
  return (*p)(x);  // <- here
}
