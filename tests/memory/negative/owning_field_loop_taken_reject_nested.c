// expect: rejected cerastes-unsupported_expression @ L28
// mode: c23, c++20
// twin: tests/memory/owning_field_loop_taken_replace.c
// Pins: 0087 item 4: a nested member `v->a.data` is refused as before ("an `owns_block` atom of something other than a pointer parameter ...")
#include <cerastes.h>
#include <stdlib.h>

struct in {
  int *data CERASTES_OWNING;
};
struct outer {
  struct in a;
  int n;
};

int f(void)
{
  struct outer *v CERASTES_OWNING = (struct outer *)calloc(1, sizeof(struct outer));
  if (v == NULL) {
    return 0;
  }
  struct outer **pv = &v;
  if (*pv == NULL) {
    return 0;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(v == NULL || v->a.data == NULL || cerastes_owns_block(v->a.data))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
  if (v != NULL) {
    free(v->a.data);
    free(v);
  }
  return 0;
}
