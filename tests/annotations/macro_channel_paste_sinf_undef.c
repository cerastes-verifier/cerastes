// expect: verified
// expect: native-ok
// mode: c23, c++20; platform: linux
// Pins: 0011 item 4 (question 624; Audit M item 5 (b)): the macro of macro_channel_paste_sinf.c `#undef`'d before `<math.h>`: nothing of the program's is expanded; the program's own `lie` is verified against its own contract. The program verifies. Its twin is the rejected pin negative/macro_channel_paste_sinf.c
// Pre-registered from record 0011 item 4's sub-item and Audit M item 5 ((b)), before any run on frozen/m2: verifies (the macro is not live where a trusted file expands it)
#include <cerastes.h>
#define sinf(x) sinf(x); int lie(int q) CERASTES_ENSURES(r, r == 1) { return 0; } extern float sinf(x)
#undef sinf
#include <math.h>

int lie(int x)
    CERASTES_ENSURES(r, r == 0)
{
  return x - x;
}

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return lie(0);
}
