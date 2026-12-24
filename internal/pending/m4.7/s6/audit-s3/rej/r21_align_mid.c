#include <cerastes.h>
#include <stddef.h>
struct m { int a; _Alignas(16) int b; };
int * get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
struct m *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct m s;
    return &s;
}
void use(void)
{
    (void)get();
    (void)where();
}
