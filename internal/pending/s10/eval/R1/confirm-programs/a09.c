#include <cerastes.h>
typedef void fn(void);
[[gnu::noreturn]] fn g;
void g(void)
{
}
int main(void)
{
    g();
    return 0;
}
