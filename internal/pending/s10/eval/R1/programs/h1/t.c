#include <cerastes.h>
_Noreturn void f(void);
void f(void) CERASTES_ENSURES(1 == 1)
{
}
int main(void)
{
    f();
    return 0;
}
