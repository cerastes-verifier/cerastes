#include <cerastes.h>
#include <stddef.h>
struct A { bool a; bool b; };
bool *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
struct A *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct A s;
    return &s;
}
int use(void)
{
    bool *p = get();
    struct A *q = where();
    q->a = true;
    *p = false;
    return 0;
}
