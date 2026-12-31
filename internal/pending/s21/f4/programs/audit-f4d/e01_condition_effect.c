// right: the condition counts
#include <cerastes.h>
#include <stdlib.h>

struct buf {
  int *data CERASTES_OWNING;
  int n;
};
int main(void)
{
  struct buf s = { NULL, 0 };
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i++ < 2) {
    if (i < 5) {
      if (s.data != NULL) {
        s.n = *s.data;
      } else {
        s.data = (int *)malloc(sizeof(int));
        if (s.data != NULL) {
          *s.data = i;
        }
      }
      continue;
    }
    free(s.data);
    s.data = (int *)malloc(sizeof(int));
  }
  free(s.data);
  s.data = NULL;
  return 0;
}
