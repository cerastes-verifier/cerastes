#include <cerastes.h>
#define L(a) (__LINE__)
unsigned long f()
    CERASTES_ENSURES(r, r == 6)
{
    return L(
 1);
}
