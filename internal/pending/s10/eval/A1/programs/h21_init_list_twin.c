// H21 twin: the two operands of + are unsequenced: must be `unsequenced`
#include <cerastes.h>
#include <stdlib.h>
int kill(int *p)
    CERASTES_REQUIRES(p != NULL && cerastes_owns_block(p))
    CERASTES_ENSURES(r, r == 0)
{
  free(p);
  return 0;
}
int main(void)
{
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 0;
  }
  *p = 0;
  int a = *p + kill(p);
  return a;
}
