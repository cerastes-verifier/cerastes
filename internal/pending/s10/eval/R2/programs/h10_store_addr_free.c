// H10: `pa[(free(p), 0)] = p;`: the stored pointer value is used after (or read after) the free in the subscript
#include <cerastes.h>
#include <stdlib.h>
int main(void)
{
  int *pa[1] = {NULL};
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 0;
  }
  pa[(free(p), 0)] = p;
  return 0;
}
