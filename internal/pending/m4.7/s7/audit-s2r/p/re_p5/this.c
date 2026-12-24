#include <cerastes.h>
#include <stddef.h>
typedef void cb_fn(void) CERASTES_ENSURES(1 == 1);
inline void run(cb_fn *f)
    CERASTES_REQUIRES(f != NULL)
    CERASTES_ENSURES(1 == 1)
{
  (void)f;
}
static void again(void)
    CERASTES_ENSURES(1 == 1)
{
  run(again);
}
int main(void)
{
  again();
  return 0;
}
