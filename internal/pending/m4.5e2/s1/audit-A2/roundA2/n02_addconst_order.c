#include <cerastes.h>
int ga[4];
int *f(void)
{
  int *q = &ga[&ga[1] < &ga[2]];
  return q;
}
