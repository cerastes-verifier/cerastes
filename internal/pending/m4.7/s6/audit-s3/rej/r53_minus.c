#include <cerastes.h>
#include <stddef.h>
struct pair { int a; int b; };
int * get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*(r - 1)));
struct pair *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct pair s;
    return &s;
}
void use(void)
{
    (void)get();
    (void)where();
}
