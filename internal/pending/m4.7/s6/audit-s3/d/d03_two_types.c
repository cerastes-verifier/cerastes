#include <cerastes.h>
#include <stddef.h>
struct one { int k; };
int *geti(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
struct one *gets1(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
struct one *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct one s;
    return &s;
}
void use(void)
{
    int *i = geti();
    struct one *o = gets1();
    CERASTES_CHECK(i != &o->k);
}
