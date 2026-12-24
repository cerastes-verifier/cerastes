#include <cerastes.h>
int g(int a) CERASTES_REQUIRES(
#include "cond.h"
) CERASTES_ENSURES(r, r == a) { return a; }
