// expect: rejected cerastes-annotation_side_effect @ L16
// expect: rejected cerastes-annotation_side_effect @ L17
// run-contracts: ok
// An atom over a place takes its address and does not load it (record 0008, "Amended by S17", item 5): no object is at the
// address here, and the place is `volatile`, so that a load would be made at every optimisation level.  For the run only:
// `cerastes verify` refuses a `volatile` read in an annotation.
#include <cerastes.h>

#include <stdint.h>

int main()
{
    // read through a `volatile`, so that the compiler does not know the address
    volatile uintptr_t where = 16U;
    volatile int* const p = reinterpret_cast<volatile int*>(where);
    CERASTES_CHECK(cerastes_owns(*p));
    CERASTES_CHECK(cerastes_reads(*p));
    CERASTES_CHECK(cerastes::owns(*p));
    CERASTES_CHECK(cerastes::reads(*p));
    return 0;
}
