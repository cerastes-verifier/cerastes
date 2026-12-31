// r25_member_struct_named.c
#include <cerastes.h>
#include <stdlib.h>
#include <string.h>

struct in {
  int x;
  int y;
};
struct buf {
  struct in *data CERASTES_OWNING;
  struct in c;
  int n;
};

int f(void)
{
  struct buf s = { NULL, { 0, 0 }, 0 };
  struct in z = { 1, 2 };
  struct in z2 = { 0, 0 };
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (s.data == NULL) {
      s.data = (struct in *)malloc(sizeof(struct in));
      if (s.data != NULL) {
        s.data->x = 1; s.data->y = 2;
      }
    }
    s.c = z;
    i = i + 1;
  }
  int r = 0;
  if (s.data != NULL) {
    r = s.data->x;
  }
  free(s.data);
  s.data = NULL;
  return r;
}
