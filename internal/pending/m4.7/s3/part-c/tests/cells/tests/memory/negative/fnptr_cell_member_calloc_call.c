// expect: error null-dereference @ L22
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_member_calloc.c
// Pins: record 0076 item 9: the zero-filled member is null and a call of it fails at the call
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

struct ops {
  int (*cb)(int);
  int k;
};

int use(int x)
{
  struct ops *s = (struct ops *)calloc(1, sizeof(struct ops));
  if (s == NULL) {
    return 0;
  }
  int r = s->cb(x);  // <- here
  free(s);
  return r;
}
