#include <cerastes.h>
typedef void fn(void);
void g(void)
{
}
_Noreturn fn g;
int main(void)
{
    g();
    return 0;
}
