// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 9 with record 0073: an `owning` pointer to a structure that holds a function pointer and is no node is accepted (no predicate is written over it); the callback is stored, compared and called through it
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
  int r = b.payload->cb(1);
  free(b.payload);
  return r * 0;
}
