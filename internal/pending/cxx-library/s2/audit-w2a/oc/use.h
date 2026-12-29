#ifndef USE_H
#define USE_H
#include <stdlib.h>
int h(int x) CERASTES_REQUIRES(0 <= x && x < 10);
#endif
