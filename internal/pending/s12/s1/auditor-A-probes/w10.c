#include <cerastes.h>
#include <stdlib.h>
#define RQ CERASTES_REQUIRES
#define EN CERASTES_ENSURES
#define INV CERASTES_INVARIANT
#define DEC CERASTES_DECREASES
int main(void)
{
  int i = 0;
  INV(0 <= i && i <= 3)
  DEC(3 - i)
  while (i < 3) {
    int *p = (int *)malloc(sizeof(int));
    if (p == NULL) {
      return 1;
    }
    *p = i;
    if (i == 1) {
      return 0;
    }
    free(p);
    i++;
  }
  return 0;
}
