// expect: rejected cerastes-unsupported_type @ L16
// expect: rejected cerastes-unsupported_expression @ L20
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_global_struct.c
// Pins: record 0076 item 10 (C6): a global array of structures that hold a function pointer is Part R's (UNSURE: the tag)
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

struct ops {
  int (*cb)(int);
  int k;
};

static struct ops t[2];  // <- here

int main(void)
{
  return t[1].k;
}
