#include <cerastes.h>
typedef __attribute__((noreturn)) void fn(void);
fn g;
void g(void)
{
}
int main(void)
{
    g();
    return 0;
}
