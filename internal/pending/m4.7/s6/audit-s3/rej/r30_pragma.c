#include <cerastes.h>
#include <stddef.h>
#pragma pack(push, 1)
struct pk { char c; int a; };
#pragma pack(pop)
struct pk * get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
struct pk *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct pk s;
    return &s;
}
void use(void)
{
    (void)get();
    (void)where();
}
