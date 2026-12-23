#include <cerastes.h>
#define STR(...) #__VA_ARGS__
#define XSTR(...) STR(__VA_ARGS__)
int h(void) CERASTES_ENSURES(r, r == 1)
{
    const char *s = XSTR(CERASTES_CHECK(1));
    return s[0] == '[' ? 1 : 2;
}
