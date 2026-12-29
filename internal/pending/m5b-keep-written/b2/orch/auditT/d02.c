#include <cerastes.h>
const int *gp;
typedef __typeof__(*gp) T;
int set(T *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && *p == 5)
    CERASTES_ENSURES(r, cerastes_owns(*p) && *p == cerastes_old(*p) + 1 && r == 6)
{
  *(int *)p = *p + 1;
  return *p;
}
int main(void)
    CERASTES_ENSURES(r, r == 6)
{
  T x = 5;
  set(&x);
  return x;
}
