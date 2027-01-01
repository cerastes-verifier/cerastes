#include <cerastes.h>
void f(void) CERASTES_ENSURES(1 == 1)
{
}
[[noreturn]] void f(void);
int main(void)
{
    f();
    return 0;
}
