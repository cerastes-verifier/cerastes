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
static int *(*const cf)(void) = slot;
[[cerastes::pure]] int *peek(void) { return cf(); }
int main(void)
{
    int *p = slot();
    int *g = get();
    *p = 3;
    *g = 5;
    CERASTES_CHECK(*p == 3);
    return *p == 3 ? 0 : 1;
}
