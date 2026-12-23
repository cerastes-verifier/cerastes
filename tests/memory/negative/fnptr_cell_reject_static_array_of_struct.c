// expect: rejected cerastes-unsupported_type @ L18
// expect: rejected cerastes-unsupported_expression @ L19
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_static_local.c
// Pins: record 0076 item 10 (C6): a `static` local array of structures that hold a function pointer is Part R's (UNSURE: the tag)
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

struct ops {
  int (*cb)(int);
  int k;
};

int use(void)
{
  static struct ops t[2];  // <- here
  return t[1].k;
}
