#include <cerastes.h>
#include <stdlib.h>
int gz;
int main(void)
{
  int *q = (int *)malloc(sizeof(int));
  if (q == NULL) { abort(); }
  *q = gz;
  free(q);
  return 0;
}
