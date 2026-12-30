// right: the loop is left whenever the store has run (the condition is false then)
#include <cerastes.h>
#include <stdlib.h>

struct buf {
  int *data CERASTES_OWNING;
  int n;
};

int f(int k)
    CERASTES_REQUIRES(0 <= k && k <= 5)
{
  struct buf s = { NULL, 0 };
  int i = 0;
  bool more = true;
  CERASTES_INVARIANT(0 <= i && i <= 5)
  CERASTES_INVARIANT(more)
  CERASTES_DECREASES(6 - i)
  do {
    if (i < k) {
      if (s.data == NULL) {
        s.data = (int *)malloc(sizeof(int));
        if (s.data != NULL) {
          *s.data = i;
        }
      } else {
        s.n = *s.data;
      }
      i = i + 1;
      continue;
    }
    more = false;
    free(s.data);
    s.data = (int *)malloc(sizeof(int));
  } while (more);
  if (s.data != NULL) {
    *s.data = 7;
    s.n = *s.data;
  }
  free(s.data);
  s.data = NULL;
  return 0;
}

int main(void)
{
  f(0);
  f(3);
  return 0;
}
