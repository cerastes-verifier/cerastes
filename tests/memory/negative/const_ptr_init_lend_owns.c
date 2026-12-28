// expect: error permission @ L21
// mode: c23, c++20
// twin: tests/memory/const_ptr_init_lend.c
// Pins: record 0078 item 11, "A lend through `gp`": `cerastes_owns(*gp)` to a callee that names `gp` while `gp` points at K
// Pre-registered from record 0078 item 11 (Part P, draft 3 and the record's final text), before any run of the built code: permission at the call by the existing row
#include <cerastes.h>
#include <stddef.h>

static const int K[3] = {1, 2, 3};
static const int *gp = K;

static int owner(void)
    CERASTES_REQUIRES(cerastes_reads(gp) && cerastes_owns(*gp))
    CERASTES_ENSURES(r, cerastes_reads(gp) && cerastes_owns(*gp))
{
  return *gp;
}

int main(void)
{
  return owner();  // <- here
}
