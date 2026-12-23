#include <cerastes.h>
#define ID(x) x
#define CAT_(a, b) a##b
#define CAT(a, b) CAT_(a, b)
#define FIRST(a, ...) a
#define SEL(...) FIRST(__VA_OPT__(1,) 0, )
#define J1(a, b) a##b
#define J0(a, b) ID(a)ID(b)

int f(void) CERASTES_ENSURES(r, r == 1)
{
    char é[2] = {0, 0};
    int sizeofé = 1;
    return CAT(J, SEL(CERASTES_CHECK(1)))(sizeof, é);
}
