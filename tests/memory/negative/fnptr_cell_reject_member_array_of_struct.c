// expect: rejected cerastes-unsupported_declaration @ L16
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_struct_nested.c
// Pins: record 0076 item 10 (C6): a member that is an array of structures that hold a function pointer is Part R's (UNSURE: the tag and the line)
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

struct ops {
  int (*cb)(int);
  int k;
};

struct table {
  struct ops in[2];  // <- here
  int n;
};

int use(void)
{
  struct table t;
  t.n = 0;
  return t.n;
}
