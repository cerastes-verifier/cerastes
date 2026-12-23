// expect: rejected cerastes-unsupported_declaration @ L11
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_member_auto.c
// Pins: record 0076 item 10 (C6): a member that is an array of function pointers stays Part R's when the pointer member itself is accepted (UNSURE: the tag)
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

struct table {
  int (*f[2])(int);  // <- here
  int n;
};

int use(void)
{
  struct table t;
  t.n = 0;
  return t.n;
}
