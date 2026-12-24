#include "pre.h"
struct node { struct node *next CERASTES_OWNING; int value; };
struct holder { struct node *root CERASTES_OWNING; int k; struct node *plain; int arr[3]; };
struct pos { int v; int a[2]; struct pos *up; };
int g(void);
int gi;
int ga[4];
void cell_p(struct cell *c, int *q)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
  (void)q;
}
void cell_n(struct cell *c, struct node *q)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
  (void)q;
}
void cell_cp(struct cell *c, const int *q)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
  (void)q;
}
void cell_ch(struct cell *c, const char *q)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
  (void)q;
}
void t(struct cell *c, int i, struct node *n, struct holder *h, struct pos *p, int *q, long lg)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
  int x = 0;
  int loc[2] = {1, 2};
  cell_n(c, n);                      /* L42 owning variable, whole */
  cell_n(c, n->next);                /* L43 item 11 link or refused */
  cell_n(c, i ? n : n);              /* L44 owning under ?: */
  cell_n(c, h->root);                /* L45 */
  cell_cp(c, q);                     /* L58 qualification conversion of a variable */
  cell_ch(c, "ab");                  /* L60 */
  cell_p(c, &gi);                    /* L64 */
  cell_set(c, p->up->up->v + ga[i] + loc[1] + *q + q[2] + 2[q] + (*p).a[i]); /* L76 accepted */
  cell_set(c, __extension__ (i + 1)); /* L79 */
  cell_set(c, (&*p)->v);             /* L91 */
  cell_set(c, (i ? p : p->up)->v);   /* L92 */
}
