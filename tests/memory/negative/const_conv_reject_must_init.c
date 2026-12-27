// expect: rejected cerastes-unsupported_annotation @ L9
// mode: c23, c++20
// twin: tests/memory/const_conv_owns.c
// Pins: `must_init` on a pointer to `const` stays refused (record 0078 item 9, 1509)
// Pre-registered from record 0078 item 9 (not built), before any run: today's refusal stays
#include <cerastes.h>
#include <stddef.h>

void f(const int *p CERASTES_MUST_INIT)  // <- here
    CERASTES_REQUIRES(cerastes_owns(*p));
