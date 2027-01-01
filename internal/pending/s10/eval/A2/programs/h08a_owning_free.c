#include <cerastes.h>
#include <stdlib.h>
void take(int n, CERASTES_OWNING_N(n) int *p)
CERASTES_REQUIRES(n == 2)
{
    free(p);
}
int main(void)
{
    int a[2] = {1, 2};
    take(2, a);
    return 0;
}
