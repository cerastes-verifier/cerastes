#include <cerastes.h>
extern bool more(int k) CERASTES_ENSURES(true);
int w(int k) CERASTES_REQUIRES(0 <= k) {
  while (more(k)) { k = 0; }
  int z = 0;
  return 1 / z;
}
