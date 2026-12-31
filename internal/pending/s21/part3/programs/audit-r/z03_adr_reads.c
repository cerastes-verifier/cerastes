#include <cerastes.h>
#include <stdlib.h>
struct hdr { int *x CERASTES_OWNING; int *peek; int n; };
int f(void)
{
  struct hdr *w CERASTES_OWNING = (struct hdr *)calloc(1, sizeof(struct hdr));
  if (w == NULL) {
    return 0;
  }
  w->n = 1;
  struct hdr **pw = &w;
  w->peek = (int *)calloc(1, sizeof(int));
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(w == NULL || w->peek == NULL || cerastes_reads(*w->peek))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
  if (w != NULL) {
    free(w->peek);
    free(w->x);
    free(w);
  }
  (void)pw;
  return 0;
}
