#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
void get(int *p, int c)
    CERASTES_REQUIRES(c == 0 || cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p));
int *where(void)
    CERASTES_ENSURES(r, r != NULL)
{
    static int s;
    return &s;
}
static void u(void)
    CERASTES_ENSURES(1 == 1)
{
    static int n;
    get(&n, 0);
}
int main(void) { u(); return 0; }
