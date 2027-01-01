#include <cerastes.h>
int main(void)
{
  const char *a = "abc";
  const char *b = (const char[]){"abc"};
  const int *c = (const int[]){1, 2};
  const int *d = (const int[]){1, 2};
  int r = (a == b) + (c == d);
  CERASTES_CHECK(r == 0);
  return r;
}
