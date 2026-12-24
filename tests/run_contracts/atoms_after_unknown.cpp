// expect: verified
// expect: native-ok
// run-contracts: ok
// An unknown chooses an arm that the program's state does not (record 0008, "Amended by S17", item 5): after the mark an atom is
// false, so the call of `count` behind it, outside its `requires` here, never happens. An atom that answered true would recurse
// until the stack ends.  (A string atom stands only as a top-level conjunct and a range atom's guard reads no memory, so no unknown
// chooses them; the block atoms are in old_freed.cpp.)
#include <cerastes.h>

CERASTES_PURE int count(const int n)
    CERASTES_REQUIRES(n >= 0)
    CERASTES_ENSURES(r, r == 0)
    CERASTES_DECREASES(n)
{
    return n == 0 ? 0 : count(n - 1);
}

int spare_c_owns = 0;
int spare_c_reads = 0;
int spare_c_live = 0;

void c_owns(const int* const p, int* const q, const int m)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_owns(*q) && (*p <= 0 || m >= 0))
    CERASTES_ENSURES(cerastes_reads(*p) && *p == cerastes_old(*p))
    CERASTES_ENSURES(cerastes_old(*p) > 0 ? cerastes_owns(*q) && count(m) == 0 : true)
{
    (void)p;
    (void)q;
    (void)m;
}

void c_reads(const int* const p, int* const q, const int m)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_reads(*q) && (*p <= 0 || m >= 0))
    CERASTES_ENSURES(cerastes_reads(*p) && *p == cerastes_old(*p))
    CERASTES_ENSURES(cerastes_old(*p) > 0 ? cerastes_reads(*q) && count(m) == 0 : true)
{
    (void)p;
    (void)q;
    (void)m;
}

void c_live(const int* const p, int* const q, const int m)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_owns(*q) && (*p <= 0 || m >= 0))
    CERASTES_ENSURES(cerastes_reads(*p) && *p == cerastes_old(*p))
    CERASTES_ENSURES(cerastes_old(*p) > 0 ? cerastes_live(q) && count(m) == 0 : true)
{
    (void)p;
    (void)q;
    (void)m;
}

int main()
{
    const int p = 0;
    c_owns(&p, &spare_c_owns, -1);
    c_reads(&p, &spare_c_reads, -1);
    c_live(&p, &spare_c_live, -1);
    return p;
}
