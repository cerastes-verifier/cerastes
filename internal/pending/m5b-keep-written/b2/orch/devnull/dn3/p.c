#include "limits.h"
int a[1] = {0};
int main(void)
{
#ifdef INT_MAX
  return a[0];
#else
  return a[1];
#endif
}
