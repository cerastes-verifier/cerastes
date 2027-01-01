#include <cerastes.h>
#include <stddef.h>
typedef int k_t(int *p);
int impl(int *p)
{
    return 1;
}
int *pass(int *p)
CERASTES_ENSURES(r, r == p)
{
    return p;
}
int main(void)
{
    int *d = NULL;
    {
        int y = 1;
        d = &y;
    }
    k_t *h = impl;
    int v = 0;
    if (h != NULL)
    {
        v = h(d);
    }
    return v - 1;
}
