// right: two owning members of one type; one is filled and read, the other is left unwritten
#include <cerastes.h>
#include <stdlib.h>

struct two {
  int *a CERASTES_OWNING;
  int *b CERASTES_OWNING;
  int n;
};

int main(void)
{
  struct two s = { NULL, NULL, 0 };
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (s.a != NULL) {
      s.n = *s.a;
    } else {
      s.a = (int *)malloc(sizeof(int));
      if (s.a != NULL) {
        *s.a = i;
      }
    }
    free(s.b);
    s.b = (int *)malloc(sizeof(int));
    i = i + 1;
  }
  free(s.a);
  s.a = NULL;
  free(s.b);
  s.b = NULL;
  return 0;
}
