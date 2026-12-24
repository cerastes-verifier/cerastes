#include <cerastes.h>
#include <stddef.h>
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void keep(int *p)
    CERASTES_REQUIRES(cerastes_live(p))
    CERASTES_ENSURES(cerastes_live(p));
int use(void)
    CERASTES_ENSURES(1 == 1)
{
    static int s;
    int *p = NULL;
    goto b;
  a:
    keep(p);
    goto c;
  b:
    p = &s;
    goto a;
  c:;
    int *g = get();
    s = 3;
    *g = 5;
    CERASTES_CHECK(s == 3);
    return 0;
}
