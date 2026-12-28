#define NE(...) __VA_OPT__(1) + 0
#include <stdlib.h>
_Static_assert(NE(CERASTES_H) == 1, "A_VALUE_IS_0");
_Static_assert(NE(CERASTES_H) == 0, "A_VALUE_IS_1");
