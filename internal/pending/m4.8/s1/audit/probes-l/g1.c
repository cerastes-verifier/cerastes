#include <cerastes.h>
struct T { int *p; int *q; };
int g_pol(int *a, int *b, int c)
[[cerastes::requires(cerastes_live(a) && cerastes_live(b) && c == 0)]]
[[cerastes::ensures(cerastes_live(a) && cerastes_live(b))]]
{
    int r = c && a < b;
    r = c || a < b;
    return r;
}
int g_fld(struct T *t, int *z, int *w)
[[cerastes::requires(cerastes_owns(*t) && cerastes_live(z) && cerastes_live(w) && t->p == z && t->q == z)]]
[[cerastes::ensures(cerastes_owns(*t) && cerastes_live(z) && cerastes_live(w))]]
{
    int r = t->p < t->q;
    t->p = w;
    r = t->p < t->q;
    return r;
}
