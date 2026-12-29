#ifndef HEADER_NAME_BUILD_CHECK_H
#define HEADER_NAME_BUILD_CHECK_H
#include <cerastes.h>
int twice(int x) CERASTES_REQUIRES(0 <= x && x < 1000) CERASTES_ENSURES(r, r == 2 * x);
#endif
