#include <cerastes.h>
int ga[4];
void take(int *p)
{
  (void)p;
}
void f(void)
{
  take(ga + (int)(&ga[2] - &ga[0]));
}
