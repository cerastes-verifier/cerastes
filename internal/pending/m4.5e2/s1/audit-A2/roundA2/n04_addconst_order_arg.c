#include <cerastes.h>
int ga[4];
void take(int *p)
{
  (void)p;
}
void f(void)
{
  take(ga + (ga + 1 < ga + 2));
}
