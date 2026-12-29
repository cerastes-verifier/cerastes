#include <cerastes.h>
#include <arpa/inet.h>
#define C2(a, b) a##b
#define CAT(a, b) C2(a, b)
#define E()
#define E2()
#define DEFER(x) x E2()
#define EVAL(x) x
#define ID(x) x
#define myhtons(x) 1
#define my__bswap_16(x) 2
#define V(x) htons(x)
#define my1(x) x
#define myz
#define FIRST(a, ...) a
#define T(x) FIRST(x)
#undef myhtons
#undef my__bswap_16
#define myhtons(x) 1,
#define my__bswap_16(x) 2,
#define L(x) C2(my, x) V E() (3)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return T(L(ID(L(z))));
}
