#include <cerastes.h>
#include <stdlib.h>
struct P { int x; int y; };
struct P ga[2];
int main(void)
{
  int *q = (int *)malloc(sizeof(int));
  if (q == NULL) { abort(); }
  *q = 1;
  free(q);
  ga[0].x = 1;
  return 0;
}
