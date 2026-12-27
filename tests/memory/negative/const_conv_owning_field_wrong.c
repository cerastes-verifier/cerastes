// expect: error leak @ L23
// mode: c23, c++20
// twin: tests/memory/const_conv_owning_field.c
// Pins: an `owning` field over a pointer to `const` holds its block: freeing the structure alone loses it
#include <cerastes.h>
#include <stdlib.h>

struct S {
  const int *q CERASTES_OWNING;
  int k;
};

int use(void)
{
  struct S *s = (struct S *)malloc(sizeof(struct S));
  if (s == NULL) {
    return 0;
  }
  s->q = (const int *)calloc(1, sizeof(int));
  s->k = 1;
  free(s);
  return 1;
}  // <- here
