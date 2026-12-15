#include <cerastes.h>
#include <stdio.h>
#define CAT3(a,b,c) a ## b ## c
#define F2(x, e) x ## e )
#define Q EAT(
#define EAT(...)
#define min 1
int f(void)
    CERASTES_ENSURES(r, r == 1)
{
    CERASTES_GHOST(int g = 0 + F2(CAT3('
, , "' __glibc_macro_warning1(push_macro(\"min\")) Q \" "), ));
#undef min
#define min 2
    CERASTES_GHOST(int h = 0 + F2(CAT3('
, , "' __glibc_macro_warning1(pop_macro(\"min\")) Q \" "), ));
    return min;
}
