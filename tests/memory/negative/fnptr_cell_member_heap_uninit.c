// expect: error uninitialized @ L22
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_member_heap.c
// Pins: record 0076 item 9: a member of a `malloc`'d structure read before it is written: `uninitialized`, as for a pointer member
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

struct ops {
  int (*cb)(int);
  int k;
};

int use(void)
{
  struct ops *s = (struct ops *)malloc(sizeof(struct ops));
  if (s == NULL) {
    return 0;
  }
  int r = s->cb != NULL;  // <- here
  free(s);
  return r;
}
