#include <cerastes.h>
#define S_(x) #x
#define EMPTY
#define EMPTY2 EMPTY
unsigned long f(void) CERASTES_ENSURES(r, r == 11)
{
    char b[sizeof(S_(a EMPTY2 b))];
    return sizeof(b);
}
