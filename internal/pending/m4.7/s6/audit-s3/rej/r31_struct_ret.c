#include <cerastes.h>
#include <stddef.h>
struct one { int k; }; struct w { struct one *p; };
struct w  get(void)
    CERASTES_ENSURES(r, r.p != NULL && cerastes_owns(*r.p));
struct one *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct one s;
    return &s;
}
void use(void)
{
    (void)get();
    (void)where();
}
