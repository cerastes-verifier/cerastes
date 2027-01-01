#include <cerastes.h>
void g0(void);
_Noreturn typeof(g0) g;
void g(void)
{
}
int main(void)
{
    g();
    return 0;
}
