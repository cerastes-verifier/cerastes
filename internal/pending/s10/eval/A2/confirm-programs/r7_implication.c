#include <cerastes.h>
int *get(CERASTES_OWNING int *p, CERASTES_OWNING int *q)
CERASTES_REQUIRES(p != 0 && q != 0)
CERASTES_ENSURES(r, cerastes_reads(*r))
{
    return *p < *q ? p : q;
}
