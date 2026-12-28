#include <cerastes.h>
long f(void) CERASTES_ENSURES(r, r == 32767)
{
    return __INT_FAST16_MAX__;
}
unsigned long g(void) CERASTES_ENSURES(r, r == 2)
{
    return sizeof(__INT_FAST16_TYPE__);
}
int main(void) { return f() == 32767 ? 0 : 1; }
