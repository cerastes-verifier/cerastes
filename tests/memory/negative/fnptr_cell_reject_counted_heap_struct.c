// expect: rejected cerastes-unsupported_expression @ L19
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_member_heap.c
// Pins: record 0076 Not built (C6): a counted heap block of structures that hold a function pointer (M8; UNSURE: the tag)
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

struct ops {
  int (*cb)(int);
  int k;
};

int use(int n)
    CERASTES_REQUIRES(0 < n && n <= 100)
{
  struct ops *t = (struct ops *)calloc((size_t)n, sizeof(struct ops));  // <- here
  if (t == NULL) {
    return -1;
  }
  free(t);
  return 0;
}
