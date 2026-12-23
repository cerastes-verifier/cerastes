/* P94 (b): operand 0 of eok_call for every callee form. */
typedef int F(int x);
struct S { F *cb; };
F *pick(int k);

void calls(F *p, F **pp, F ***ppp, struct S s, struct S *ps, F *tab[], int i, int v)
{
    p(v);           /* C1 */
    (*p)(v);        /* C2 */
    (p)(v);         /* C3 */
    s.cb(v);        /* C4 */
    ps->cb(v);      /* C5 */
    (*ps->cb)(v);   /* C6 */
    (**pp)(v);      /* C7 */
    (*pp)(v);       /* C8 */
    (***ppp)(v);    /* C9 */
    tab[i](v);      /* C10 */
    (*tab[i])(v);   /* C11 */
    pick(i)(v);     /* C12 */
    (*pick(i))(v);  /* C13 */
    (**p)(v);       /* C14 (C's rule: a designator decays again) */
    (&*p)(v);       /* C15 */
    (i ? p : tab[0])(v); /* C16 */
    (i, p)(v);      /* C17 */
    ((F *)p)(v);    /* C18 */
}
