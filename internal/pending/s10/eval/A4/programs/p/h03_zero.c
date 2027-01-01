#include <cerastes.h>
#include <stdlib.h>
#include <stddef.h>

int fill(size_t n)
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return -1;
  }
  p[0] = 7;
  int r = p[0];
  free(p);
  return r;
}

int zero(void)
{
  char *p = (char *)malloc(0);
  if (p == NULL) {
    return -1;
  }
  p[0] = 7;
  int r = p[0];
  free(p);
  return r;
}

int czero(size_t n)
{
  int *p = (int *)calloc(n, sizeof(int));
  if (p == NULL) {
    return -1;
  }
  int r = p[0];
  free(p);
  return r;
}

int main(void)
{
  return fill(0) + zero() + czero(0) == 14 ? 0 : 1;
}
