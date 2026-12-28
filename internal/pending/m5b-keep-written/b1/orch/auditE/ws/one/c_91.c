#include <cerastes.h>
#define S_(x) #x
#define XS(x) S_(x)
#define EMPTY
#define VO(...) x __VA_OPT__( __VA_ARGS__ ) y
unsigned long f(void) CERASTES_ENSURES(r, r == 4)
{
    char b[sizeof(XS(VO(EMPTY)))];
    return sizeof(b);
}
