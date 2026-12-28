#include <cerastes.h>
int f(void) CERASTES_ENSURES(r, r == 1) {
#if __INT_FAST32_WIDTH__ == 32
  return 1;
#else
  return 2;
#endif
}
