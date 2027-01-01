#include <cerastes.h>
typedef void fn(void);
fn g;
[[noreturn]] fn g;
void g(void)
{
}
int main(void)
{
    g();
    return 0;
}
