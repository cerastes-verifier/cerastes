#include <cerastes.h>
#include <stddef.h>
struct P {
  int x;
  int y;
};
void sink(struct P *)
{
  (void)0;
}
void f(int *ip)
    CERASTES_REQUIRES(cerastes_owns(*ip))
    CERASTES_ENSURES(cerastes_owns(*ip))
{
  sink((struct P *)ip);
}
