#include <cerastes.h>
#include <stddef.h>
struct in { int k; }; struct out { struct in i; };
struct out * get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
struct in *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct in s;
    return &s;
}
void use(void)
{
    (void)get();
    (void)where();
}
