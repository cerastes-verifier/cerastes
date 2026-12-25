// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 3 (question 1504): `owning` on a parameter, a result, a local and a field of pointer-to-`const` type, each freed through a cast
// Pre-registered from record 0078 item 3 (Part C), before any run: verified in both modes
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct box {
  const int *data CERASTES_OWNING;
  int n;
};

CERASTES_OWNING const int *make_zero(void)
{
  return (const int *)calloc(1, sizeof(int));
}

void set_cell(CERASTES_OWNING const int *p)
{
  if (p != NULL) {
    *(int *)p = 1;
  }
}

int local(void)
{
  CERASTES_OWNING const int *p = make_zero();
  if (p == NULL) {
    return -1;
  }
  int v = *p;
  free((void *)p);
  return v;
}

int hand_over(void)
{
  int x = 0;
  set_cell(&x);
  x = 3;
  return x;
}

void box_destroy(struct box *b)
    CERASTES_REQUIRES(b == NULL || cerastes_owns_block(b))
{
  if (b != NULL) {
    free((void *)b->data);
    free(b);
  }
}

int use_box(void)
{
  struct box *b = (struct box *)malloc(sizeof(struct box));
  if (b == NULL) {
    return 1;
  }
  b->data = make_zero();
  b->n = 0;
  box_destroy(b);
  return 0;
}
