// expect: error lifetime @ L17
// mode: c23, c++20
// twin: tests/memory/const_obj_fnptr_pp_cell.c
// Pins: the positive without `param`'s precondition: a null test of a pointer parameter that no atom says is null or alive
// Pre-registered from record 0078 item 2 (Part L), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int param(int (*const *pp)(int))
{
  return pp != NULL;  // <- here
}

int local(void)
{
  int (*const p)(int) = inc; int (*const *pp)(int) = &p;
  return pp != NULL;
}
