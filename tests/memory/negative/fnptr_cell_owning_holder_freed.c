// expect: error permission @ L36
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_owning_holder.c
// Pins: record 0076 item 9: the callback read through the `owning` pointer after `free`: the cell went with its block
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

typedef int (*FP)(int);

static int inc(int x)
    CERASTES_ENSURES(r, r == 0)
{
  return x * 0;
}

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
  o->cb = inc;
  b.payload = o;
  CERASTES_CHECK(b.payload->cb == inc);
  free(b.payload);
  return b.payload->cb != NULL;  // <- here
}
