#include <cerastes.h>
#include <stddef.h>
struct __attribute__((packed)) pk { int a; int b; };
int * get(void)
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
