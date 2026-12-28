#ifndef HEADER_NAME_BUILD_USE_H
#define HEADER_NAME_BUILD_USE_H
#include <stdlib.h>
int h(int x) CERASTES_REQUIRES(0 <= x && x < 10);
#endif
