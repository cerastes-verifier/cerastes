// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 16 (f) (the mixed block; heap_array_one_and_n.c for `char`): one unit holds a one-object `char` block (`malloc(sizeof(char))`) and a counted one (`malloc(n)`): the view cache is keyed by (routine, pointee, counted), so both stand: the one-object call keeps `len == 1`, the counted one `len == n`, and both `free`s are the length-generic rows; neither block is mistaken for the other; a third function holds both
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; verifies in both modes
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int one(void)
    CERASTES_ENSURES(r, r == 3 || r == -1)
{
  char *p = (char *)malloc(sizeof(char));
  if (p == NULL) {
    return -1;
  }
  *p = 3;
  int v = *p;
  free(p);
  return v;
}

int many(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 4 || r == -1)
{
  char *q = (char *)malloc(n);
  if (q == NULL) {
    return -1;
  }
  q[0] = 4;
  int w = q[0];
  free(q);
  return w;
}

int both(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 7 || r == -1)
{
  char *p = (char *)malloc(sizeof(char));
  char *q = (char *)malloc(n);
  if (p == NULL || q == NULL) {
    free(p);
    free(q);
    return -1;
  }
  *p = 3;
  q[n - 1] = 4;
  int s = *p + q[n - 1];
  free(p);
  free(q);
  return s;
}
