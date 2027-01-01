// H09: the address of an inner block's local is kept in an array cell and in a member, then compared and read
#include <cerastes.h>
#include <stddef.h>
struct W { int *p; int k; };
int main(void)
{
  int *a[2] = {NULL, NULL};
  struct W w = {NULL, 0};
  {
    int x = 1;
    a[1] = &x;
    w.p = &x;
  }
  int r = 0;
  if (a[1] != NULL) {
    r += 1;
  }
  if (w.p != NULL) {
    r += 2;
  }
  return r - 3;
}
