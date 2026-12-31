// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a loop that writes one member of a local structure keeps the other (record 0085), and keeps a heap structure's `long` member, beside a structure whose `data` block a written `owns_block(v->data)` atom holds (record 0087 item 4)
// Pre-registered (M4.8) for the joined tree, before its first run there; the program was corrected once after that run
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct buf {
  int *data CERASTES_OWNING;
  long n;
};

struct pair {
  int a;
  int b;
};

int main(void)
{
  struct buf *v CERASTES_OWNING = (struct buf *)calloc(1, sizeof(struct buf));
  if (v == NULL) {
    return 0;
  }
  v->data = (int *)malloc(sizeof(int));
  if (v->data != NULL) {
    *v->data = 1;
  }
  v->n = 7;
  [[maybe_unused]] struct pair t = {5, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(v->data == NULL || cerastes_owns_block(v->data))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    t.b = i;
    i = i + 1;
  }
  CERASTES_CHECK(t.a == 5 && v->n == 7);
  free(v->data);
  free(v);
  return 0;
}
