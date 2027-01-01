#include <cerastes.h>
static int n;
volatile void gv(void);
volatile void gv(void)
{
    n = n + 1;
}
typedef volatile void vret(void);
vret g18;
void g18(void)
{
    n = n + 1;
}
int main(void)
{
    gv();
    g18();
    return n - 2;
}
