// expect: rejected cerastes-unsupported_expression @ L9
// mode: c23, c++20
// twin: tests/memory/lit_ptr_local_init.c
// Pins: a lemma that names a literal in its contract: refused (M8)
// Pre-registered from record 0075 item 9 (M8) (Part C1), before any run: rejected at the marked line (UNCERTAIN: tag)
#include <cerastes.h>
#include <stddef.h>
CERASTES_LEMMA(void lit_lemma(void)
    CERASTES_REQUIRES("abc"[0] == 'a')  // <- here
    CERASTES_ENSURES(true)
{
})
