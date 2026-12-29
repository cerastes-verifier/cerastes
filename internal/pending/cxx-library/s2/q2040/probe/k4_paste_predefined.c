#include <cerastes.h>
#include <stddef.h>
#define CAT_(a, b) a##b
#define CAT(a, b) CAT_(a, b)
#define F(x) x
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    int v_127 = 1;
    int v_0x7f = 2;
    return CAT(v_, __SCHAR_MAX__);
}
