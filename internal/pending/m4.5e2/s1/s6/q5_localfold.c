#include <cerastes.h>

long local_fold(void)
{
  int a[4] = {1, 2, 3, 4};
  return &a[3] - &a[1];
}
