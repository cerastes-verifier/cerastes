#include <cerastes.h>
#define S_(x) #x
#define EMPTY
#define VOS(...) __VA_OPT__(a) b
unsigned long f(void) CERASTES_ENSURES(r, r == 11)
{
    char b[sizeof(S_(VOS(EMPTY)))];
    return sizeof(b);
}
