#include <cerastes.h>
#define STR(...) #__VA_ARGS__
#define XSTR(...) STR(__VA_ARGS__)
enum { N = sizeof(XSTR(CERASTES_CHECK(1))) };
int h(void) CERASTES_ENSURES(r, r == 1) { return N > 1 ? 1 : 2; }
