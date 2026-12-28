#include <atomic>
#include <cerastes.h>
#define S_(x) #x
#define XS(x) S_(x)
unsigned long f() CERASTES_ENSURES(r, r == 8)
{
    char b[sizeof(XS(ATOMIC_FLAG_INIT))];
    return sizeof(b);
}
int main() { return (int)f(); }
