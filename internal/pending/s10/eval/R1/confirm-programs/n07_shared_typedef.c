#include <cerastes.h>
typedef void fn(void);
fn g1;
fn tick;
_Noreturn void g1(void);
__attribute__((noreturn)) fn g2;
int main(void)
{
    int a[1] = {0};
    int i = 5;
    tick();
    return a[i];
}
