#include <cerastes.h>
#include <stddef.h>

unsigned char *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
unsigned char *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static unsigned char s;
    return &s;
}
void use(void)
{
    unsigned char *r = get();
    unsigned char *q = where();
    *q = 3;
    *r = 5;
    CERASTES_CHECK(*q == 3);
}
