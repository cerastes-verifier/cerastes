#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct two { char a[4]; char b[4]; };
CERASTES_PURE bool nn(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE bool ng(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] < 0; }
void h(const char *s, const int *w, int c)
    CERASTES_REQUIRES(cerastes_string(s) && cerastes_reads_range(w, 2) && c == 0 && w[0] >= 0 && w[1] >= 0)
    CERASTES_ENSURES(cerastes_string(s) && cerastes_reads_range(w, 2))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && c == 0)
  CERASTES_INVARIANT(c > 0 ? c == 7 : cerastes_forall(nn, w, cerastes_strlen(s) == 0 ? 1 : 2))
  CERASTES_DECREASES(3 - i)
  while (i < 3) { i++; }
}
int main(void) { return 0; }
