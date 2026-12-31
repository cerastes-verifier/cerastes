// right: the member holds a written block at the entry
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
    *s.data = 5;
  }
  int i = 0;
  CERASTES_INVARIANT(i == 0)
  CERASTES_DECREASES(1 - i)
  do {
    if (s.data != NULL) {
      s.n = *s.data;
      free(s.data);
    }
    s.data = (int *)malloc(sizeof(int));
    i = i + 1;
  } while (i < 1);
  free(s.data);
  s.data = NULL;
  return 0;
}
