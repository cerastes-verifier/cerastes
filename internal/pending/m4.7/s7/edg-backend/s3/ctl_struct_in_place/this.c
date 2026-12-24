#include <cerastes.h>
#include <stddef.h>
struct pair { int a; int b; };
struct pair *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void where(void)
{
    static struct pair s;
    struct pair *g = get();
    s.a = 3;
    (&s)->b = 4;
    *&s.a = 3;
    (*&s).b = 4;
    CERASTES_CHECK(&s != NULL);
    CERASTES_CHECK(&s != g);
    CERASTES_CHECK(&s.a != NULL);
    g->a = 5;
    CERASTES_CHECK(s.a == 3 && (&s)->b == 4);
}
