// probe: a pointer local into a string literal used in a loop, no character array in the unit
#include <cerastes.h>
int main(void)
{
  const char *c = "abc";
  int i = 0;
  int t = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && 0 <= t && t <= i)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (*c == 'a') {
      t += 1;
    }
    i += 1;
  }
  return 0;
}

#include <stddef.h>
#include <stdlib.h>
void u_heap(void)
{
  int *p = (int *)malloc(sizeof(int));
  free(p);
}
