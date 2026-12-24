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

typedef int (*fn_t)(int v);
struct mbox { enum color col; int n; struct mbox *self; };
int two(struct cell *c, int a, int b)
    CERASTES_REQUIRES(cell(c)) CERASTES_ENSURES(cell(c))
{ return a > b ? 1 : 0; }
int *cip(struct cell *c, int a)
    CERASTES_REQUIRES(cell(c)) CERASTES_ENSURES(cell(c))
{ return NULL; }
void t(struct cell *c, int i)
    CERASTES_REQUIRES(cell(c) && 0 <= i && i < 2)
    CERASTES_ENSURES(cell(c))
{
  struct mbox *b = (struct mbox *)malloc(sizeof(struct mbox));
  if (b == NULL) {
    abort();
  }
  switch (i) { int q; case 1: q = two(c, i + 1, 2); (void)q; break; case 2: two(c, i + 1, 3); }
  free(b);
}
