#include <cerastes.h>
#include <stdlib.h>
#include <string.h>
enum E { E_A, E_B };
int w7(const enum E *e, int z)
CERASTES_REQUIRES(cerastes_reads(*e) && (*e == E_A || *e == E_B || 1 / z == 0))
CERASTES_ENSURES(r, cerastes_reads(*e) && r <= 1)
{ return *e == E_A ? 0 : *e == E_B ? 1 : 1 / z; }
int store(int v)
CERASTES_REQUIRES(0 <= v && v < 10)
{
    enum E x = (enum E)v;
    return w7(&x, 0);
}
int block(int v)
CERASTES_REQUIRES(0 <= v && v < 10)
{
    enum E *x = (enum E *)malloc(sizeof(enum E));
    if (x == NULL) { return 0; }
    *(unsigned int *)x = (unsigned int)v;
    int r = w7(x, 0);
    free(x);
    return r;
}
int main(void)
{
    return store(5) + block(5);
}
