#include <cerastes.h>
#include <stdatomic.h>
typedef int handler(int x)
    CERASTES_REQUIRES(x < 100)
    CERASTES_ENSURES(r, r == x + 1);
static int add1(int x)
    CERASTES_REQUIRES(x < 100)
    CERASTES_ENSURES(r, r == x + 1)
{
    return x + 1;
}
int main()
    CERASTES_ENSURES(r, r == 3)
{
    handler *kill_dependency = add1;
    (void)kill_dependency;
    return kill_dependency(3);
}
