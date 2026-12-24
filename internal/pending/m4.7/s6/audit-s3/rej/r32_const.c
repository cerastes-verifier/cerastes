#include <cerastes.h>
#include <stddef.h>
struct one { int k; };
const struct one * get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_reads(*r));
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
