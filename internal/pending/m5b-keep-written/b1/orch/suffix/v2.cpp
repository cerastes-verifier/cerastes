#include <cerastes.h>
#define S_(x) #x
#define XS(x) S_(x)
#define EMPTY
unsigned long f() CERASTES_ENSURES(r, r == 9)
{
    char b[sizeof(XS('c'EMPTY))];
    return sizeof(b);
}
int main() { return (int)f(); }
