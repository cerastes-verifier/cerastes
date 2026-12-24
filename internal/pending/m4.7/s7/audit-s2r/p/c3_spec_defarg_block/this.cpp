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
[[cerastes::pure]] int *inner(int *(*f)()) { return f(); }
[[cerastes::pure]] int *peek() { int *inner(int *(*f)() = slot); return inner(); }
int main()
{
    int *p = slot();
    int *g = get();
    *p = 3;
    *g = 5;
    CERASTES_CHECK(*p == 3);
    return *p == 3 ? 0 : 1;
}
