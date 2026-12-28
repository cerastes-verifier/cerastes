#include <cerastes.h>
#include <stddef.h>
int main(void) CERASTES_ENSURES(r, r == 1) {
#ifdef __STDDEF_H
  return 1;
#else
  return 2;
#endif
}
