// expect: error permission @ L32
// mode: c23, c++20
// twin: tests/memory/loop_atom_read_back_edge.c
// Pins: 0087 item 7: the body frees the block it then claims; ownership missing when an iteration ends is reported at the closing brace of the loop's body (the Memory page)
// Pre-registered from record 0087 item 7 and the Memory page: the closing brace of the loop's body (first written at the clause, a wrong line)
#include <cerastes.h>
#include <stdlib.h>
struct hdr { int *x CERASTES_OWNING; int n; };
int main(void)
{
  struct hdr *w CERASTES_OWNING = (struct hdr *)calloc(1, sizeof(struct hdr));
  if (w == NULL) {
    return 0;
  }
  struct hdr **pw = &w;
  int *q = NULL;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(w == NULL || w->n != 0 || q == NULL)
  CERASTES_INVARIANT(w == NULL || w->n == 0 || q == NULL || cerastes_owns_block(q))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (w != NULL && w->n == 0) {
      q = (int *)malloc(sizeof(int));
      if (q != NULL) {
        *q = 1;
      }
      free(q);
      w->n = 1;
    }
    i = i + 1;
  }
  free(q);
  if (*pw != NULL) {
    free(w->x);
    free(w);
  }
  return 0;
}
