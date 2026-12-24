// expect: rejected cerastes-unsupported_annotation @ L13
// run-contracts: 1 ok
// run-contracts: 2 refused has no member named @ L13
// An unknown has no members: `cerastes_old(e).m` does not compile.
#include <cerastes.h>

struct cell {
    int x;
};

void keep(const cell* const p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(cerastes_reads(*p) && cerastes_old(*p).x == p->x)
{
}

int main()
{
    cell c = {0};
    keep(&c);
    return c.x;
}
