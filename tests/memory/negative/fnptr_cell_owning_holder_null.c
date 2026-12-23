// expect: error null-dereference @ L29
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_owning_holder.c
// Pins: record 0076 item 6: a null callback stored through the structure that an `owning` pointer then takes
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

typedef int (*FP)(int);

struct ops {
  FP cb;
};

struct box {
  CERASTES_OWNING struct ops *payload;
};

int use(void)
{
  struct box b = {NULL};
  struct ops *o = (struct ops *)malloc(sizeof(struct ops));
  if (o == NULL) {
    return 0;
  }
  o->cb = NULL;
  b.payload = o;
  CERASTES_CHECK(b.payload->cb == NULL);
  int r = b.payload->cb(1);  // <- here
  free(b.payload);
  return r * 0;
}
