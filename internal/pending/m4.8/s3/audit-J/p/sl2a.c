#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct two { char a[4]; char b[4]; };
CERASTES_PURE bool nn(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE bool ng(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] < 0; }
int main(void)
{
  int w[3] = {1, 2, 3};
  char *s = (char *)calloc(1, 1);
  if (s == NULL) { return 0; }
  int c = 0;
  free(s);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && c == 0)
  CERASTES_INVARIANT(c > 0 ? c == 7 : cerastes_forall(nn, w, (int)(cerastes_strlen(s) + 1)))
  CERASTES_DECREASES(3 - i)
  while (i < 3) { i++; }
  return w[0] * 0;
}
