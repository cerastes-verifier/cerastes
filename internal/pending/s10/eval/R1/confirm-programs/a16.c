#include <cerastes.h>
typedef void fn(void);
static void h(void)
{
}
int main(void)
{
    __attribute__((noreturn)) fn *p = h;
    p();
    return 0;
}
