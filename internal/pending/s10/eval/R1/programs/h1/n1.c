#include <cerastes.h>
typedef void fn(void);
_Noreturn fn g;
void g(void)
{
}
int main(void)
{
    g();
    return 0;
}
