#include <cerastes.h>
void f(void) CERASTES_ENSURES(1 == 1)
{
}
int main(void)
{
    _Noreturn void f(void);
    f();
    return 0;
}
