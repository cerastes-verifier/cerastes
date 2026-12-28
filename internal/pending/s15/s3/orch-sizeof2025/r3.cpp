#include <atomic>
#include <cerastes.h>
#define S_(x) #x
#define XS(x) S_(x)
unsigned long f() CERASTES_ENSURES(r, r == 8)
{
    return sizeof(XS(ATOMIC_FLAG_INIT));
}
