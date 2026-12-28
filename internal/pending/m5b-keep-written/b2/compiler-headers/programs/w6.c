#include <cerastes.h>
#include <limits.h>
int main(void) CERASTES_ENSURES(r, r == 1) {
#ifdef __CLANG_LIMITS_H
  return 1;
#else
  return 2;
#endif
}
