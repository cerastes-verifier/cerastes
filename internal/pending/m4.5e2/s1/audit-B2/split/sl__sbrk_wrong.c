// audit B2 probe sl.c: an owning member of a local structure, given an interior value through an int ** alias (&s.q), a loop, no free [split: sbrk_wrong]
#include <cerastes.h>
#include <stdlib.h>
#include <stddef.h>

struct buf {
  int *q CERASTES_OWNING;
  int n;
};

// interior made in the body, break; then free of the member (an interior pointer)
int sbrk_wrong(void)
{
  struct buf s;
  s.n = 0;
  s.q = (int *)malloc(sizeof(int));
  if (s.q == NULL) {
    return -1;
  }
  int **pp = &s.q;
  int a[3] = {0, 0, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    a[i] = i;
    if (i == 1) {
      (*pp)++;
      break;
    }
    i += 1;
  }
  return 0;
}
