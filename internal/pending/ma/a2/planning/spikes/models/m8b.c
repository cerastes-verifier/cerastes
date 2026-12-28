#include <cerastes.h>
// the same block over a local array
void blk_cpuid(unsigned leaf, unsigned sub, unsigned *regs)
    CERASTES_REQUIRES(cerastes_owns(regs[0]) && cerastes_owns(regs[1]) && cerastes_owns(regs[2]) && cerastes_owns(regs[3]))
    CERASTES_ENSURES(cerastes_owns(regs[0]) && cerastes_owns(regs[1]) && cerastes_owns(regs[2]) && cerastes_owns(regs[3]) && regs[0] >= 1);
unsigned cpu(unsigned leaf, unsigned sub)
    CERASTES_ENSURES(res, res >= 1)
{
    unsigned regs[4] = {0, 0, 0, 0};
    blk_cpuid(leaf, sub, regs);
    return regs[0];
}
