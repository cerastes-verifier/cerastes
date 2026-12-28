#include "h.h"

int a[1] = {0};

int main(void)
{
#ifdef MINE
  return a[1];
#else
  return a[0];
#endif
}
