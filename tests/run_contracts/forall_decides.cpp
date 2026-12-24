// expect: rejected cerastes-unsupported_annotation @ L11
// expect: rejected cerastes-unsupported_annotation @ L18
// run-contracts: ok
// `cerastes_forall` answers true (record 0008, "Amended by S17", item 4): as with every value that is not known, `||` ends
// there and `?:` takes its first arm, so the division by zero behind it is never made.  For the run only: `cerastes verify`
// refuses a quantifier in these positions.
#include <cerastes.h>

void either(const int n)
    CERASTES_REQUIRES(n == 0)
    CERASTES_ENSURES(cerastes_forall([](const int i) { return i == i; }) || 10 / n == 1)
{
    (void)n;
}

void arm(const int n)
    CERASTES_REQUIRES(n == 0)
    CERASTES_ENSURES(cerastes_forall([](const int i) { return i == i; }) ? true : 10 / n == 1)
{
    (void)n;
}

int main()
{
    either(0);
    arm(0);
    return 0;
}
