// expect: verified
// expect: native-ok
// mode: c23, c++20; platform: linux
// Pins: 0011 item 4 (question 624; Audit M item 5 (a)): the macro of macro_channel_predefined_text.c `#undef`'d before `<stddef.h>`: `size_t` is the platform's. The program verifies. Its twin is the rejected pin negative/macro_channel_predefined_text.c (no `#undef`)
// Pre-registered from record 0011 item 4's sub-item and Audit M item 5 ((a)), before any run on frozen/m2: verifies (the macro is not live where a trusted file expands it)
#include <cerastes.h>
#define unsigned signed
#undef unsigned
#include <stddef.h>

size_t f(size_t x)
    CERASTES_ENSURES(r, r == x)
{
  return x;
}
