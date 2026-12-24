#include <cerastes.h>
#include <stddef.h>
#include <type_traits>
extern "C" int *get()
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
static int *slot()
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static int s;
    return &s;
}
[[cerastes::pure]] int *inner(int *(*const &f)()) { return f(); }
[[cerastes::pure]] int *peek() { return inner(std::integral_constant<int *(*)(), slot>::value); }
int main()
{
    int *p = slot();
    int *g = get();
    *p = 3;
    *g = 5;
    CERASTES_CHECK(*p == 3);
    return *p == 3 ? 0 : 1;
}
