
#include "aud_defs.h"
#define AUD_WORD ivdep
#pragma push_macro("AUD_WORD")
#include "aud_redef.h"
#pragma pop_macro("AUD_WORD")
int f(int k)
{
  return k;
}
#include "aud_use.h"
int g;

#include <cerastes.h>
int add(int a)
    CERASTES_REQUIRES(a < 10)
    CERASTES_ENSURES(r, r == a + 1)
{
    return a + 1;
}
