#include <cerastes.h>
#define OPT(...) __VA_OPT__(+ 1)
#if 0 OPT(CERASTES_CHECK(1))
int h(void) CERASTES_ENSURES(r, r == 1) { return 1; }
#else
int h(void) CERASTES_ENSURES(r, r == 1) { return 2; }
#endif
