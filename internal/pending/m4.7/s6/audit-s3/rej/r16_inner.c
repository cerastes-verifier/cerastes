#include <cerastes.h>
#include <stddef.h>
struct in { int k; }; struct out { struct in i; };
struct in * get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
struct out *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct out s;
    return &s;
}
void use(void)
{
    (void)get();
    (void)where();
}
