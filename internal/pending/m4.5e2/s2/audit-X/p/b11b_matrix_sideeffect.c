#include <cerastes.h>
#include <stddef.h>
struct W {
  int n;
  int m[2][2];
};
void gw(struct W *)
{
  (void)0;
}
void gw2(struct W *, struct W *)
{
  (void)0;
}
int hw(struct W *)
{
  return 0;
}
void f(int c)
    CERASTES_REQUIRES(0 <= c && c < 2)
{
  struct W v[2];
  int i = 0;
  gw(&v[i++]);
  gw((i = c, &v[i]));
  int k = 0;
  int *ip = &k;
  gw(&v[(*ip = 1)]);
  gw2(&v[0], &v[1]);
  gw(&v[hw(&v[0]) == 0 ? 1 : 0]);
}
