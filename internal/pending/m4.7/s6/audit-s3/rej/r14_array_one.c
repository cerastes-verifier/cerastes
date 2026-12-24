#include <cerastes.h>
#include <stddef.h>
struct arr { int v[1]; };
struct arr * get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
struct arr *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct arr s;
    return &s;
}
void use(void)
{
    (void)get();
    (void)where();
}
