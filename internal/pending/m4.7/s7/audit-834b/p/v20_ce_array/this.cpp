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

[[cerastes::pure]] int peek() { constexpr int *t[2] = {nullptr, &gx}; for (int *const *q = t; q != t + 2; ++q) if (*q) **q = 5; return 0; }
int main()
{
    gx = 3;
    tick();
    CERASTES_CHECK(gx == 3);
    return gx == 3 ? 0 : 1;
}
