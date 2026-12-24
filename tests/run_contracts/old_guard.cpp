// expect: verified
// expect: native-ok
// run-contracts: ok
// The way out after a mark (record 0008, "Amended by S17", item 6): an unknown condition takes the first arm of `?:` and skips the
// right operand of `||`, so `100 / *g` is never evaluated here. If it were, the program would divide by zero.
#include <cerastes.h>

int look(const int* const g)
    CERASTES_REQUIRES(cerastes_reads(*g) && 0 <= *g && *g <= 1000)
    CERASTES_ENSURES(cerastes_reads(*g) && (cerastes_old(*g) == 0 || 100 / *g <= 100))
    CERASTES_ENSURES(cerastes_old(*g) == 0 ? true : 100 / *g <= 100)
{
    return *g;
}

int main()
{
    int g = 0;
    const int zero = look(&g);
    g = 4;
    const int four = look(&g);
    return zero == 0 && four == 4 ? 0 : 1;
}
