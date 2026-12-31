#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct two { char a[4]; char b[4]; };
CERASTES_PURE bool nn(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE bool ng(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] < 0; }
char *mv(const char *x, char *y, const int *w)
    CERASTES_REQUIRES(cerastes_string(x) && cerastes_string(y) && cerastes_reads_range(w, 2) && w[0] >= 0 && w[1] >= 0)
    CERASTES_ENSURES(r, cerastes_string(x) && cerastes_string(y) && cerastes_reads_range(w, 2) && (r == NULL || (x <= r && r <= x + cerastes_strlen(x))) && (cerastes_forall(nn, w, 2) || r == NULL))
{
  (void)x; (void)w;
  return (char *)x;
}
int main(void)
{
  char sa[4] = "abc";
  char sb[4] = "de";
  int w[2] = {1, 2};
  char *p = mv(sa, sb, w);
  if (p != NULL) { long d = p - sa; w[0] = d > 100; }
  return w[0] * 0 + (p == NULL) * 0;
}
