#include <cerastes.h>
#include <stddef.h>
#include <type_traits>
#include <memory>
#include <utility>
#include <array>
#include <atomic>
#include <tuple>
#include <optional>
#include <functional>
#include <initializer_list>
#include <compare>
#include <typeinfo>
#include <new>

extern "C" int *get()
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
static int *slot()
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static int s;
    return &s;
}
using IC = std::integral_constant<int *(*)(), slot>;

[[cerastes::pure]] int *peek() { using J = std::is_same<int, int>; using K = std::conditional_t<J::value, IC, void>; auto *t = &K::value; return (*t)(); }
int main()
{
    int *p = slot();
    int *g = get();
    *p = 3;
    *g = 5;
    CERASTES_CHECK(*p == 3);
    return *p == 3 ? 0 : 1;
}
