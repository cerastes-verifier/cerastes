#include <cerastes.h>
#include <stddef.h>

void keep(int *p)
    CERASTES_ENSURES(true);
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns_range(r, 2));
int run(void)
    CERASTES_ENSURES(true)
{
    static struct T { int a; int b; } st;
    st.b = 3;
    keep(&st.a);
    st.b = 3;
    int *g = get();
    g[1] = 5;
    CERASTES_CHECK(st.b == 3);
    return st.b == 3 ? 0 : 1;
}
