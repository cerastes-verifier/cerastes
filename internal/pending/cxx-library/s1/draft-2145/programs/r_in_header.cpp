#include <cstdlib>
#include <cerastes.h>
#include "own.h"
int f() CERASTES_ENSURES(r, r == 1) { return 1; }
