#include <cerastes.h>
#include <stdlib.h>
_Noreturn void g0(void);
void g0(void)
{
    exit(0);
}
__typeof__(g0) g;
void g(void)
{
}
int main(void)
{
    g();
    return 0;
}
