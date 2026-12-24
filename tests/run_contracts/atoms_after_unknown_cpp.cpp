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

int spare_cpp_owns = 0;
int spare_cpp_reads = 0;
int spare_cpp_live = 0;

void cpp_owns(const int* const p, int* const q, const int m)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes::owns(*q) && (*p <= 0 || m >= 0))
    CERASTES_ENSURES(cerastes_reads(*p) && *p == cerastes_old(*p))
    CERASTES_ENSURES(cerastes_old(*p) > 0 ? cerastes::owns(*q) && count(m) == 0 : true)
{
    (void)p;
    (void)q;
    (void)m;
}

void cpp_reads(const int* const p, int* const q, const int m)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes::reads(*q) && (*p <= 0 || m >= 0))
    CERASTES_ENSURES(cerastes_reads(*p) && *p == cerastes_old(*p))
    CERASTES_ENSURES(cerastes_old(*p) > 0 ? cerastes::reads(*q) && count(m) == 0 : true)
{
    (void)p;
    (void)q;
    (void)m;
}

void cpp_live(const int* const p, int* const q, const int m)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes::owns(*q) && (*p <= 0 || m >= 0))
    CERASTES_ENSURES(cerastes_reads(*p) && *p == cerastes_old(*p))
    CERASTES_ENSURES(cerastes_old(*p) > 0 ? cerastes::live(q) && count(m) == 0 : true)
{
    (void)p;
    (void)q;
    (void)m;
}

int main()
{
    const int p = 0;
    cpp_owns(&p, &spare_cpp_owns, -1);
    cpp_reads(&p, &spare_cpp_reads, -1);
    cpp_live(&p, &spare_cpp_live, -1);
    return p;
}
