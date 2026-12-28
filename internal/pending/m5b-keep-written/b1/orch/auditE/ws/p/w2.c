#include <cerastes.h>
#define S_(x) #x
#define XS(x) S_(x)
#define EMPTY
unsigned long f(void) CERASTES_ENSURES(r, r == 3)
{
    return sizeof(XS(+EMPTY +));
}
int main(void) { return (int)f(); }
