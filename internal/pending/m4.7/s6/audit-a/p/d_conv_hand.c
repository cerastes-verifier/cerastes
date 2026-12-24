#include "pre.h"
int gi;
enum color { RED, GREEN = 70000 };
#define SETTER(name, T) void name(struct cell *c, T v) CERASTES_REQUIRES(cell(c)) CERASTES_ENSURES(cell(c)) { CERASTES_UNFOLD(cell(c)); c->x = 0; CERASTES_FOLD(cell(c)); (void)v; }
SETTER(cell_set_short, short)
SETTER(cell_set_uc, unsigned char)
SETTER(cell_set_bool, bool)
SETTER(cell_set_enum, enum color)
SETTER(cell_set_u, unsigned)
SETTER(cell_set_ll, long long)
void t(struct cell *c, int i, long big, enum color e, short sh)
    CERASTES_REQUIRES(cell(c) && 0 <= i && i < 10)
    CERASTES_ENSURES(cell(c))
{
  { short a1 = i + 40000; cell_set_short(c, a1); }
  { unsigned char a2 = i - 1; cell_set_uc(c, a2); }
  { bool a3 = i + 1; cell_set_bool(c, a3); }
  { int a5 = e; cell_set(c, a5); }
  { unsigned a6 = i - 1; cell_set_u(c, a6); }
  { int a7 = big; cell_set(c, a7); }
  { long long a8 = sh; cell_set_ll(c, a8); }
  { int a9 = big + 1; cell_set(c, a9); }
  { short a10 = big; cell_set_short(c, a10); }
  { unsigned char a11 = -1; cell_set_uc(c, a11); }
  { short a12 = 70000; cell_set_short(c, a12); }
}
