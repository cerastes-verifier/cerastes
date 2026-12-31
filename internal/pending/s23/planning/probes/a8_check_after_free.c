#include <cerastes.h>
#include <stdlib.h>
void f(void)
{
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return;
  }
  free(p);
  CERASTES_CHECK(p != NULL);
}
