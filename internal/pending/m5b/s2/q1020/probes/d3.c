#include <cerastes.h>
#define STR(...) #__VA_ARGS__
#define XSTR(...) STR(__VA_ARGS__)
int h(void) CERASTES_ENSURES(r, r > 1) { char a[sizeof(XSTR(CERASTES_CHECK(1)))]; return (int)sizeof(a); }
