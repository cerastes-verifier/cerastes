#include <cerastes.h>
#include <stddef.h>
#include <type_traits>
#include <memory>
#include <tuple>
#include <iterator>
#include <functional>
#include <bit>
#include <optional>
#include <string_view>
#include <span>

static int gx;
extern "C" void tick()
    CERASTES_ENSURES(true);
static void wr(int *) CERASTES_ENSURES(true) { gx = 5; }
using DL = std::integral_constant<void (*)(int *), wr>;

[[cerastes::pure]] int peek() { constexpr void (&r)(int *) = wr; r(nullptr); return 0; }
int main()
{
    gx = 3;
    tick();
    CERASTES_CHECK(gx == 3);
    return gx == 3 ? 0 : 1;
}
