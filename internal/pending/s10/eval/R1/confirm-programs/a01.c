#include <cerastes.h>
typedef void fn(void);
fn g;
_Noreturn void g(void);
void g(void)
{
}
int main(void)
{
    g();
    return 0;
}
