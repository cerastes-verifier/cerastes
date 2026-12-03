#include <cerastes.h>
int f(void)
{
  int m[2][3] = {{1, 2, 3}, {4, 5, 6}};
  return (*(m + 1))[0];
}
