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
  cell_set_short(c, i + 40000);
  cell_set_uc(c, i - 1);
  cell_set_bool(c, i + 1);
  cell_set(c, e);
  cell_set_u(c, i - 1);
  cell_set(c, big);
  cell_set_ll(c, sh);
  cell_set(c, big + 1);
  cell_set_short(c, big);
  cell_set_uc(c, -1);
  cell_set_short(c, 70000);
}
