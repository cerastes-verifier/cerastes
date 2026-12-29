#include <cerastes.h>
#include <stdio.h>
#define VERSION_MAJOR 1
#define VERSION_MINOR 4
#define STR_(x) #x
#define STR(x) STR_(x)
#define VERSION_STRING STR(VERSION_MAJOR) "." STR(VERSION_MINOR)
#define VERSION_NUM(a, b) ((a) * 100 + (b))
#if VERSION_NUM(VERSION_MAJOR, VERSION_MINOR) >= 104
#define NEW_API 1
#endif
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    const char* s = VERSION_STRING;
    return s[0] == '1' && NEW_API;
}
