#include <cerastes.h>
#include <stdlib.h>
struct P { int a; };
int main(void)
{
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 0;
  }
  *p = 1;
  struct P d[2] = {{0}, {0}};
  struct P s[2] = {{10}, {11}};
  d[(int){(free(p), 1)}] = s[*p];
  return d[1].a - 11;
}
