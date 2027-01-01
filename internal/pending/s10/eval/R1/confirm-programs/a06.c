#include <cerastes.h>
typedef void fn(void);
__attribute__((noreturn)) fn g;
void g(void)
{
}
int main(void)
{
    g();
    return 0;
}
