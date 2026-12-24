#include <cerastes.h>
#include <stddef.h>

extern "C" int *get()
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
static int *slot()
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static int s;
    return &s;
}
struct M { [[cerastes::pure]] static int *peek(); };
int *M::peek() { return slot(); }
int main()
{
    int *p = slot();
    int *g = get();
    *p = 3;
    *g = 5;
    CERASTES_CHECK(*p == 3);
    return *p == 3 ? 0 : 1;
}
