#include <cerastes.h>
#define OPT(...) __VA_OPT__(+ 1)
#define LATER OPT
int h(void) CERASTES_ENSURES(r, r == 2) { return 1 LATER(CERASTES_CHECK(1)); }
