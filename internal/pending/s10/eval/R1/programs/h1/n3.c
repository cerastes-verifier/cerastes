#include <cerastes.h>
void g(void)
{
}
_Noreturn void g(void), h(void);
void h(void)
{
}
int main(void)
{
    h();
    return 0;
}
