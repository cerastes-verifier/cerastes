// right: the member of a member; the source holds the same nested structure
#include <cerastes.h>
#include <stdlib.h>

struct buf {
  int *data CERASTES_OWNING;
  int n;
};
struct out {
  int k;
  struct buf in;
};

int main(void)
{
  struct out s = { 0, { NULL, 0 } };
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    struct out t = { 0, { NULL, 0 } };
    t.in.data = (int *)malloc(sizeof(int));
    free(s.in.data);
    s.in = t.in;
    t.in.data = NULL;
    i = i + 1;
  }
  free(s.in.data);
  s.in.data = NULL;
  return 0;
}
