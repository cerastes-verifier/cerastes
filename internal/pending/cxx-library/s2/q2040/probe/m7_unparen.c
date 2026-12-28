#include <cerastes.h>
#include <limits.h>
#define UNP(...) __VA_ARGS__
#define APPLY_(f, x) f x
#define APPLY(f, x) APPLY_(f, x)
#define CAT_(a, b) a##b
#define CAT(a, b) CAT_(a, b)
int main(void)
    CERASTES_ENSURES(r, r == 3)
{
    int v_127 = 1;
    int v_0x7f = 10;
    return CAT(v_, APPLY(UNP, UCHAR_MAX));
}
