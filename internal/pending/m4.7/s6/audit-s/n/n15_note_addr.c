#include <cerastes.h>
#include <stddef.h>
struct A { int v; int w; };
struct B { long k; };
void note(struct A *p)
    CERASTES_REQUIRES(p != NULL);
struct B *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
int count(void)
{
    static struct A s;
    note(&s);
    s.v = 3;
    struct B *p = get();
    p->k = 5;
    CERASTES_CHECK(s.v == 3);
    return s.v;
}
