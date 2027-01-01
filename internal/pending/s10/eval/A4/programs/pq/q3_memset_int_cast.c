#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

struct A { int a[2]; int n; };

int main(void)
{
  int a[2];
  memset((char *)a, 0, 2);
  if (a[1] != 0) {
    return 1;
  }
  return 0;
}
