#include "pre.h"
enum class E : int { A = 1, B = 70000 };
void cell_p(struct cell *c, int *q)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
  (void)q;
}
void cell_b(struct cell *c, bool q)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
  (void)q;
}
void cell_e(struct cell *c, E q)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
  (void)q;
}
void t(struct cell *c, int i, long lg, const int *cq, int *q, E e, bool b)
    CERASTES_REQUIRES(cell(c) && 0 <= i && i < 10)
    CERASTES_ENSURES(cell(c))
{
  cell_set(c, static_cast<int>(lg));        /* L26 */
  cell_set(c, int(lg));                     /* L27 */
  cell_set(c, bool(i));                     /* L28 */
  cell_p(c, const_cast<int *>(cq));         /* L29 */
  cell_p(c, nullptr);                       /* L30 */
  cell_set(c, static_cast<int>(e));         /* L31 */
  cell_e(c, static_cast<E>(i));             /* L32 */
  cell_b(c, q);                             /* L33 pointer to bool */
  cell_b(c, i);                             /* L34 int to bool */
  cell_set(c, b);                           /* L35 bool to int */
  cell_set(c, b + b);                       /* L36 */
  cell_b(c, q != nullptr && *q > 0);        /* L37 */
  cell_set(c, reinterpret_cast<long>(q) > 0); /* L38 */
  cell_p(c, i ? q : nullptr);               /* L39 */
  cell_set(c, [](int k) { return k; }(i));  /* L40 */
  cell_set(c, e == E::A ? 1 : 2);           /* L41 */
  cell_set(c, static_cast<bool>(q));        /* L42 */
  cell_set(c, static_cast<int>(static_cast<short>(lg)));  /* L43 */
  cell_set(c, sizeof(lg) + alignof(long));  /* L44 */
  cell_set(c, noexcept(i + 1));             /* L45 */
}
