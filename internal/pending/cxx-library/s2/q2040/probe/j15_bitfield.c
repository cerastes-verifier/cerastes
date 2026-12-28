#include <cerastes.h>
#include <limits.h>
#define S(x) #x
#define XS(x) S(x)
struct T { int a : sizeof(XS(INT_MIN)); };
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    struct T t = {0};
    t.a = 1 << 16;
    return t.a != 0;
}
