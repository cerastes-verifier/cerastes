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
{ return v > 0 ? red : green; }
int *cell_ip(struct cell *c, int v)
    CERASTES_REQUIRES(cell(c)) CERASTES_ENSURES(cell(c))
{ return NULL; }
void t(struct cell *c, struct box *b, int i)
    CERASTES_REQUIRES(cell(c) && 0 <= i && i < 2 && cerastes_owns(*b))
    CERASTES_ENSURES(cell(c) && cerastes_owns(*b))
{
  b->flag = cell_put(c, i + 1);
}
