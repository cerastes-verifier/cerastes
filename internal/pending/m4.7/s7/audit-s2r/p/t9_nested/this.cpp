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
[[cerastes::pure]] int *peek() { using C = std::integral_constant<int *(*)(), slot>; return std::integral_constant<const int *(*const *)(), nullptr>::value == nullptr ? C::value() : nullptr; }
int main()
{
    int *p = slot();
    int *g = get();
    *p = 3;
    *g = 5;
    CERASTES_CHECK(*p == 3);
    return *p == 3 ? 0 : 1;
}
