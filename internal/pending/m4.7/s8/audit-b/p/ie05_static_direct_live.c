#include <cerastes.h>
#include <stddef.h>
void give(int* p) CERASTES_REQUIRES(cerastes_live(p)) CERASTES_ENSURES(cerastes_live(p));

void where(void)
{
  static int s;
  give(&s);
}
