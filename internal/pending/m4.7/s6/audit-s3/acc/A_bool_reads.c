#include <cerastes.h>
#include <stddef.h>

bool *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_reads(*r));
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
    CERASTES_CHECK(&(*r) != &(*q));
}
