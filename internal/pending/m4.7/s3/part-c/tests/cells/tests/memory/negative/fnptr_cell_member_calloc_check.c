// expect: error check @ L22
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_member_calloc.c
// Pins: record 0076 item 9: the zero-filled member is not non-null: the zero-value site of `calloc`'s view states null, not unknown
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
  struct ops *s = (struct ops *)calloc(1, sizeof(struct ops));
  if (s == NULL) {
    return 0;
  }
  CERASTES_CHECK(s->cb != NULL);  // <- here
  free(s);
  return 1;
}
