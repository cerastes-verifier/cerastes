#include <cerastes.h>
#include <stddef.h>

bool *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
bool *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static bool s;
    return &s;
}
void use(void)
{
    bool *r = get();
    bool *q = where();
    *q = true;
    *r = false;
    CERASTES_CHECK(*q == true);
}
