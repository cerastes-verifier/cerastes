// expect: error check @ L20
// expect: error lifetime @ L20
// expect: error pointer-comparison @ L20
// mode: c23
// c-only: C's external linkage; C++'s external `gp` has no target (`const_ptr_init_reject_external_cpp.cpp`)
// twin: tests/memory/const_ptr_init_global.c
// Pins: record 0078 item 11 (b): in a function that is not `main`, an external pointer global is not known to point at K
// Pre-registered from record 0078 item 11 (Part P, draft 3 and the record's final text), before any run of the built code: check at the marked line
// Corrected after the first run of the built code: a comparison in code asks its two rows too where `gp`'s target is unknown; C++ refuses the comparison at the front
#include <cerastes.h>
#include <stddef.h>

static const int K[3] = {1, 2, 3};
const int *gp = K;

int at_once(void)
    CERASTES_REQUIRES(cerastes_reads(gp))
    CERASTES_ENSURES(cerastes_reads(gp))
{
  CERASTES_CHECK(gp == K);  // <- here
  return 0;
}
