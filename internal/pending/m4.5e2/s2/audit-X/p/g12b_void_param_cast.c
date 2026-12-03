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
void f(void *vp)
    CERASTES_REQUIRES(cerastes_live(vp))
    CERASTES_ENSURES(cerastes_live(vp))
{
  sink((struct P *)vp);
}
