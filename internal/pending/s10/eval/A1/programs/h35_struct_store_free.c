// H35: a struct copy (its pointer leaf loaded from a cell) stored beside free(p) in the index of the destination
#include <cerastes.h>
#include <stdlib.h>
struct W { int *p; int k; };
int main(void)
{
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 0;
  }
  struct W h = {p, 0};
  struct W *hp = &h;
  struct W v[2] = {{NULL, 0}, {NULL, 0}};
  v[(free(p), 1)] = *hp;
  return v[1].k;
}
