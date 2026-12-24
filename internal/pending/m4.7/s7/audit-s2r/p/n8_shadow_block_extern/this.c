#include <cerastes.h>
#include <stddef.h>
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
static int *slot(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static int s;
    return &s;
}
int *peek(void) CERASTES_ENSURES(true) { int slot = 1; { extern int *slot(void); return slot(); } }
int main(void)
{
    int *p = slot();
    int *g = get();
    *p = 3;
    *g = 5;
    CERASTES_CHECK(*p == 3);
    return *p == 3 ? 0 : 1;
}
