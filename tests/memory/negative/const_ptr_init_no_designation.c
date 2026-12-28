// expect: error null-dereference @ L20
// expect: error lifetime @ L20
// expect: error out-of-bounds @ L20
// expect: error permission @ L20
// mode: c23, c++20
// twin: tests/memory/const_ptr_init_global.c
// Pins: record 0078 item 11 (b): a function that names only `gp` and lacks `gp == K` may not read K's element through it (the dropped conjunct of `const_ptr_init_global.c`'s `second`)
// Pre-registered from record 0078 item 11 (Part P, draft 3 and the record's final text), before any run of the built code: null-dereference at the read (the first row of a loaded pointer, as il-analyst-L's hand text pb3 fails); UNSURE: the category
// Corrected after the first run of the built code: beside `null-dereference` the read through a pointer of unknown target is `lifetime`, `out-of-bounds` and `permission`
#include <cerastes.h>
#include <stddef.h>

static const int K[3] = {1, 2, 3};
static const int *gp = K;

int second(void)
    CERASTES_REQUIRES(cerastes_reads(gp))
    CERASTES_ENSURES(cerastes_reads(gp))
{
  return gp[1];  // <- here
}
