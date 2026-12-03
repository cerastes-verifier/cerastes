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
struct P g;
struct P ga[3];
void f(int i)
    CERASTES_REQUIRES(0 <= i && i < 3)
{
  sink(&g);
  sink(&ga[i]);
  sink(ga);
  sink(&ga[3]);
}
