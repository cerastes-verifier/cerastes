// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0087 item 3: what a fill flag starts with: a copy into a named structure with an `int` member is no store into the heap block (was: a false alarm)
// Expected from record 0087 table T-O (a prototype, one run in C23), before this file's first run on the build
#include <cerastes.h>
#include <stdlib.h>

struct buf {
  int *data CERASTES_OWNING;
  int n;
};

int tick(int i)
    CERASTES_REQUIRES(0 <= i && i < 10)
    CERASTES_ENSURES(r, r == i + 1)
{
  return i + 1;
}

int f(void)
{
  struct buf s = { NULL, 0 };
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    struct buf t = { NULL, 0 };
    t.data = (int *)malloc(sizeof(int));
    free(s.data);
    s = t;
    t.data = NULL;
    i = tick(i);
  }
  free(s.data);
  s.data = NULL;
  return 0;
}
