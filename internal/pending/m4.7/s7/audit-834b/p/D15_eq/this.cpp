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

static int gx;
extern "C" void tick()
    CERASTES_ENSURES(true);

[[cerastes::pure]] int peek() { std::array<int, 1> a{1}, b{1}; return a == b; }
int main()
{
    gx = 3;
    tick();
    CERASTES_CHECK(gx == 3);
    return gx == 3 ? 0 : 1;
}
