#include <cerastes.h>
typedef void fn(void);
fn g __attribute__((noreturn));
void g(void)
{
}
int main(void)
{
    g();
    return 0;
}
