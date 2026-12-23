// expect: rejected cerastes-unsupported_type @ L23
// expect: rejected cerastes-unsupported_expression @ L24
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_member_auto.c
// Pins: record 0076 item 10 (C6): an automatic array of structures that hold a function pointer is Part R's (UNSURE: the tag)
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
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

int use(void)
{
  struct ops t[2] = {{inc, 0}, {inc, 1}};  // <- here
  return t[1].k;
}
