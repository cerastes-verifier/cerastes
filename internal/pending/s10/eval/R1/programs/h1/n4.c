#include <cerastes.h>
static void g(void)
{
}
static _Noreturn void (*const fp)(void) = g;
int main(void)
{
    g();
    return 0;
}
