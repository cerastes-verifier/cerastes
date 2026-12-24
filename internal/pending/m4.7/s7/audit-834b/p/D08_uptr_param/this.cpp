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
static void wr(int *) CERASTES_ENSURES(true) { gx = 5; }
using DL = std::integral_constant<void (*)(int *), wr>;
[[cerastes::pure]] int h(std::unique_ptr<int, DL> u) { return 0; }
[[cerastes::pure]] int peek() { return 0; }
int main()
{
    gx = 3;
    tick();
    CERASTES_CHECK(gx == 3);
    return gx == 3 ? 0 : 1;
}
