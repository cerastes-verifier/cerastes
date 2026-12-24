#include "pre.h"
enum color { red, green };
struct box {
  int count;
  short small;
  bool flag;
  unsigned char uc;
  long long ll;
  enum color col;
  const int *cip;
  int *ip;
  int arr[3];
};
enum color cell_col(struct cell *c, int v)
    CERASTES_REQUIRES(cell(c)) CERASTES_ENSURES(cell(c))
{ return red; }
int *cell_ip(struct cell *c, int v)
    CERASTES_REQUIRES(cell(c)) CERASTES_ENSURES(cell(c))
{ return NULL; }
void t(struct cell *c, int i)
    CERASTES_REQUIRES(cell(c) && 0 <= i && i < 2)
    CERASTES_ENSURES(cell(c))
{
  struct box *b = (struct box *)malloc(sizeof(struct box));
  if (b == NULL) {
    abort();
  }
  int j; for (j = cell_put(c, i + 1); j < 3; j++) CERASTES_INVARIANT(cell(c) && cerastes_owns(*b)) CERASTES_DECREASES(3 - j) { }
  free(b);
}
