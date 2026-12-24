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
  cell_set(c, n->next->value);       /* L38 owning link read at depth */
  cell_set(c, n->next == NULL);      /* L39 */
  cell_set(c, h->root->value);       /* L40 */
  cell_set(c, h->root != NULL);      /* L41 */
  cell_n(c, n);                      /* L42 owning variable, whole */
  cell_n(c, n->next);                /* L43 item 11 link or refused */
  cell_n(c, i ? n : n);              /* L44 owning under ?: */
  cell_n(c, h->root);                /* L45 */
  cell_n(c, i ? h->plain : n->next); /* L46 */
  cell_p(c, &x);                     /* L47 */
  cell_p(c, &p->v);                  /* L48 */
  cell_p(c, p->a);                   /* L49 decay */
  cell_p(c, loc);                    /* L50 decay */
  cell_p(c, q + 1);                  /* L51 */
  cell_p(c, &q[1]);                  /* L52 */
  cell_set(c, *(q + 1));             /* L53 */
  cell_set(c, q - q);                /* L54 */
  cell_p(c, (int *)lg);              /* L55 */
  cell_set(c, (int)(long)q);         /* L56 pointer to integer cast */
  cell_p(c, (int *)p);               /* L57 pointer cast */
  cell_cp(c, q);                     /* L58 qualification conversion of a variable */
  cell_cp(c, p->a);                  /* L59 */
  cell_ch(c, "ab");                  /* L60 */
  cell_ch(c, i ? "ab" : "cd");       /* L61 */
  cell_p(c, i ? &x : q);             /* L62 */
  cell_p(c, i ? ga : q);             /* L63 */
  cell_p(c, &gi);                    /* L64 */
  cell_set(c, x = 3);                /* L65 */
  cell_set(c, x++);                  /* L66 */
  cell_set(c, (x, 3));               /* L67 */
  cell_set(c, g());                  /* L68 */
  cell_set(c, i ? g() : 1);          /* L69 */
  cell_set(c, (int)g());             /* L70 */
  cell_set(c, i ?: 2);               /* L71 */
  cell_set(c, ({ int z = 1; z; }));  /* L72 */
  cell_set(c, (int){3});             /* L73 */
  cell_set(c, __builtin_expect(i, 1)); /* L74 */
  cell_set(c, _Generic(i, int: 1, default: g())); /* L75 */
  cell_set(c, p->up->up->v + ga[i] + loc[1] + *q + q[2] + 2[q] + (*p).a[i]); /* L76 accepted */
  cell_set(c, sizeof(int[i]) > 2);   /* L77 */
  cell_set(c, __builtin_abs(i));     /* L78 */
  cell_set(c, __extension__ (i + 1)); /* L79 */
  cell_set(c, (i + 1, i));           /* L80 */
  cell_set(c, cell_put(c, 1) + 0);   /* L81 */
  cell_set(c, p->v ? g() : 1);       /* L82 */
  cell_set(c, i && g());             /* L83 */
  cell_set(c, !g());                 /* L84 */
  cell_set(c, -g());                 /* L85 */
  cell_set(c, ga[g()]);              /* L86 */
  cell_set(c, p[g()].v);             /* L87 */
  cell_set(c, (&x)[0]);              /* L88 */
  cell_set(c, *&x);                  /* L89 */
  cell_set(c, (*&p)->v);             /* L90 */
  cell_set(c, (&*p)->v);             /* L91 */
  cell_set(c, (i ? p : p->up)->v);   /* L92 */
  cell_set(c, (x = 1, p)->v);        /* L93 */
  cell_set(c, (p = p->up)->v);       /* L94 */
  cell_set(c, (*(x++, &p))->v);      /* L95 */
  cell_set(c, ((struct pos *)q)->v); /* L96 */
}
