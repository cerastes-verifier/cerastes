#include <cerastes.h>
#include <stddef.h>
struct c { char a; char b; };
char * get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
struct c *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct c s;
    return &s;
}
void use(void)
{
    (void)get();
    (void)where();
}
