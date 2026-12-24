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
  double d = 1.5;
  cell_set(c, i < d);       /* L27 */
  cell_set(c, (int)d);      /* L28 */
  cell_set(c, i + (int)d);  /* L29 */
  float fl = 2.0f;
  cell_set(c, fl == fl);    /* L31 */
  cell_set(c, !d);          /* L32 */
  cell_set(c, d ? 1 : 2);   /* L33 */
  cell_set(c, d && i);      /* L34 */
  cell_set_short(c, i + 40000);   /* L35 narrowing at the parameter */
  cell_set_uc(c, i - 1);          /* L36 */
  cell_set_bool(c, i + 1);        /* L37 */
  cell_set_enum(c, e);            /* L38 */
  cell_set(c, e);                 /* L39 enum to int */
  cell_set_u(c, i - 1);           /* L40 int to unsigned */
  cell_set(c, big);               /* L41 long to int (a variable with a conversion) */
  cell_set_ll(c, sh);             /* L42 */
  cell_set(c, big + 1);           /* L43 */
  cell_set_short(c, big);         /* L44 */
  cell_set_short(c, 70000);       /* L45 constant out of range */
  cell_set_uc(c, -1);             /* L46 */
}
