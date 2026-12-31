// Right. The loop's last turn stores a new block and leaves by `break`; every turn that ends keeps a written block.
#include <cerastes.h>
#include <stdlib.h>

struct buf {
  int *data CERASTES_OWNING;
  int n;
};

int main(void)
{
  struct buf s = { NULL, 0 };
  s.data = (int *)malloc(sizeof(int));
  if (s.data != NULL) {
    *s.data = 1;
  }
  int r = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (s.data != NULL) {
      r = *s.data;
    }
    if (i == 2) {
      free(s.data);
      s.data = (int *)malloc(sizeof(int));
      s.n = i;
      break;
    }
    i = i + 1;
  }
  free(s.data);
  s.data = NULL;
  return r - r;
}
