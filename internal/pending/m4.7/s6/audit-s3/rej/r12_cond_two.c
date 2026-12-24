#include <cerastes.h>
#include <stddef.h>
struct one { int k; }; int flag;
struct one * get(void)
    CERASTES_ENSURES(r, r != NULL && (flag != 0 ? cerastes_owns(*r) : cerastes_reads(*r)));
struct one *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct one s;
    return &s;
}
void use(void)
{
    (void)get();
    (void)where();
}
