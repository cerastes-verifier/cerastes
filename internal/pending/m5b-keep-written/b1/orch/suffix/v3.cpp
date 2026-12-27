#include <cerastes.h>
#define S_(x) #x
#define XS(x) S_(x)
#include <inttypes.h>
unsigned long f() CERASTES_ENSURES(r, r == 10)
{
    char b[sizeof(XS("%"PRId64))];
    return sizeof(b);
}
int main() { return (int)f(); }
