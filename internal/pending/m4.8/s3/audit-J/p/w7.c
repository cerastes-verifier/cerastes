#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int main(void)
{
  char *h = (char *)malloc(1);
  if (h == NULL) { return 0; }
  *h = 'a';
  int c = 0;
  char *p = c ? h : (char *)"abc";
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { *p = 'x'; /* wrong */ i++; }
  free(h);
  return 0;
}
