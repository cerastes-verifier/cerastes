#include <cerastes.h>
int f(void) CERASTES_ENSURES(r, r == 3) { CERASTES_CHECK(1 +
1 == 2); return __LINE__; }
