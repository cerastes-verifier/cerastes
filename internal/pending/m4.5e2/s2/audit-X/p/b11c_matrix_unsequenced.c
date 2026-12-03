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
void f(void)
{
  struct W v[2];
  int k = 0;
  int *ip = &k;
  *ip = 1;
  gw2(&v[k], (k = 0, &v[1]));
}
