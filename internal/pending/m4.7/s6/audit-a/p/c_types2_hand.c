#include "pre.h"
int gi;
enum color { RED, GREEN = 70000 };
void cell_set_short(struct cell *c, short v)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c));
void cell_set_uc(struct cell *c, unsigned char v)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c));
void cell_set_bool(struct cell *c, bool v)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c));
void cell_set_enum(struct cell *c, enum color v)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c));
void cell_set_u(struct cell *c, unsigned v)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c));
void cell_set_ll(struct cell *c, long long v)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c));
void t(struct cell *c, int i, long big, enum color e, short sh)
    CERASTES_REQUIRES(cell(c) && 0 <= i && i < 10)
    CERASTES_ENSURES(cell(c))
{
  { short a1 = i + 40000; cell_set_short(c, a1); }
  { unsigned char a2 = i - 1; cell_set_uc(c, a2); }
  { bool a3 = i + 1; cell_set_bool(c, a3); }
  cell_set_enum(c, e);
  { int a5 = e; cell_set(c, a5); }
  { unsigned a6 = i - 1; cell_set_u(c, a6); }
  { int a7 = big; cell_set(c, a7); }
  { long long a8 = sh; cell_set_ll(c, a8); }
  { int a9 = big + 1; cell_set(c, a9); }
  { short a10 = big; cell_set_short(c, a10); }
}
