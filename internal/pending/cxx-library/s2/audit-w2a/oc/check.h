#ifndef CHECK_H
#define CHECK_H
#include <cerastes.h>
int twice(int x) CERASTES_REQUIRES(0 <= x && x < 1000) CERASTES_ENSURES(r, r == 2 * x);
#endif
