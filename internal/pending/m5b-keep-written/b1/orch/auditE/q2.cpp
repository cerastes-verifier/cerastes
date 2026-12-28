#include <cstddef>
#include <cerastes.h>
#define S_(x) #x
#define XS(x) S_(x)
struct T { int a; int b; };
unsigned long f() CERASTES_ENSURES(r, r == 25)
{
    char b[sizeof(XS(offsetof(T, b)))];
    return sizeof(b);
}
int main() { return (int)f(); }
