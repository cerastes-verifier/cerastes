#include <cerastes.h>
void f(void) CERASTES_ENSURES(1 == 1)
{
}
int main(void)
{
    [[noreturn]] void f(void);
    f();
    return 0;
}
