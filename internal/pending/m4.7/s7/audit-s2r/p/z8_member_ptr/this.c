#include <cerastes.h>
#include <stddef.h>
struct T { int a; int b; };
void keep(int *p)
    CERASTES_ENSURES(true);
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
int run(void)
    CERASTES_ENSURES(true)
{
    static struct T st;
    st.b = 3;
    struct T *q = &st; int *m = &q->b; keep(m);
    st.b = 3;
    int *g = get();
    *g = 5;
    CERASTES_CHECK(st.b == 3);
    return st.b == 3 ? 0 : 1;
}
