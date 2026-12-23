#include <cerastes.h>
#define STR(...) #__VA_ARGS__
#define XSTR(...) STR(__VA_ARGS__)
int h(int k) CERASTES_ENSURES(r, r == 1 || k != 1) { switch (k) { case (sizeof(XSTR(CERASTES_CHECK(1))) > 1): return 1; default: return 2; } }
