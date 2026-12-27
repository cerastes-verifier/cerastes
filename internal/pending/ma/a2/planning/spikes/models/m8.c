#include <cerastes.h>
// "cpuid" : "=a"(regs[0]), "=b"(regs[1]), "=c"(regs[2]), "=d"(regs[3]) : "0"(leaf), "2"(sub): four element outputs on one pointer
void blk_cpuid(unsigned leaf, unsigned sub, unsigned *regs)
    CERASTES_REQUIRES(cerastes_owns(regs[0]) && cerastes_owns(regs[1]) && cerastes_owns(regs[2]) && cerastes_owns(regs[3]))
    CERASTES_ENSURES(cerastes_owns(regs[0]) && cerastes_owns(regs[1]) && cerastes_owns(regs[2]) && cerastes_owns(regs[3]) && regs[0] >= 1);
unsigned cpu(unsigned leaf, unsigned sub, unsigned *regs)
    CERASTES_REQUIRES(cerastes_owns_range(regs, 4))
    CERASTES_ENSURES(res, cerastes_owns_range(regs, 4) && res >= 1)
{
    blk_cpuid(leaf, sub, regs);
    return regs[0];
}
