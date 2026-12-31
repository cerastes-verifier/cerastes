// n09_from_node.c
#include <cerastes.h>
#include <stdlib.h>
#include <string.h>

struct buf {
  int *data CERASTES_OWNING;
  int n;
};

int f(void)
{
  struct buf *p = (struct buf *)malloc(sizeof(struct buf));
  if (p == NULL) {
    return 0;
  }
  p->n = 0;
  p->data = (int *)malloc(sizeof(int));
  if (p->data != NULL) {
    *p->data = 1;
  }
  struct buf s = { NULL, 0 };
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    int *tmp = (int *)malloc(sizeof(int));
    free(tmp);
    if (i == 0) {
      free(s.data);
      s.data = p->data;
      p->data = NULL;
    }
    s.n = i;
    i = i + 1;
  }
  free(p->data);
  free(p);
  int r = 0;
  if (s.data != NULL) {
    r = *s.data;
  }
  free(s.data);
  s.data = NULL;
  return r;
}
