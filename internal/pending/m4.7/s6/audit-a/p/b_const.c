#include "pre.h"
int g(void);
int gg;
#ifdef __cplusplus
constexpr int cf(int x) { return x + 1; }
#endif
void t(struct cell *c, int i)
    CERASTES_REQUIRES(cell(c) && 0 <= i && i < 10)
    CERASTES_ENSURES(cell(c))
{
  cell_set(c, sizeof(i++));        /* L11 */
  cell_set(c, 0 ? g() : 3);        /* L12 */
  cell_set(c, 1 || g());           /* L13 */
  cell_set(c, 0 && (gg = 4));      /* L14 */
  cell_set(c, (int)sizeof(g()));   /* L15 */
  cell_set(c, 1 ? 2 : i++);        /* L16 */
  cell_set(c, __builtin_constant_p(g()));  /* L17 */
#ifdef __cplusplus
  cell_set(c, cf(3));              /* L19 */
  cell_set(c, cf(i));              /* L20 */
  cell_set(c, noexcept(g()));      /* L21 */
#endif
  cell_set(c, (0, 3));             /* L23 */
  cell_set(c, i * 0 + 1 ? 5 : g()); /* L24 */
  cell_set(c, -1);                 /* L25 */
  cell_set(c, 2147483647 + 0);     /* L26 */
  cell_set(c, 1 << 40 > 0);        /* L27 */
  cell_set(c, 5 / (i - i));        /* L28 */
}
