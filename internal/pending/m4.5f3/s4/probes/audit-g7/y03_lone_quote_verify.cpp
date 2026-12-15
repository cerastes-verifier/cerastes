#include <cerastes.h>
#include <utility>
#define CAT3(a,b,c) a ## b ## c
#define F2(x, e) x ## e )
#define Q EAT(
#define EAT(...)
#define min 1
int f()
    CERASTES_ENSURES(r, r == 1)
{
    CERASTES_GHOST(int g = 0 + F2(CAT3('
, , "' _LIBCPP_PUSH_MACROS Q \" "), ));
#undef min
#define min 2
    CERASTES_GHOST(int h = 0 + F2(CAT3('
, , "' _LIBCPP_POP_MACROS Q \" "), ));
    return min;
}
