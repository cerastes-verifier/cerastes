#include <cerastes.h>
typedef void fun(void);
volatile fun g;
void g(void) CERASTES_ENSURES(1 == 1)
{
}
int main(void)
{
  g();
  return 0;
}
