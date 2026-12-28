#include <stddef.h>
#include <cerastes.h>
#define S_(x) #x
#define XS(x) S_(x)
unsigned long f(void) CERASTES_ENSURES(r, r == 11)
{
    char b[sizeof(XS(NULL))];
    return sizeof(b);
}
int main(void) { return (int)f(); }
