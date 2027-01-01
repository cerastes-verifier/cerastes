#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

struct A { int a[2]; int n; };

int main(void)
{
  char b[4] = "abc";
  strcat(b, "defgh");
  return b[0] == 97 ? 0 : 1;
}
