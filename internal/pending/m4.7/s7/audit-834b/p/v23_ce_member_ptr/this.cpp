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
struct SS { int a; int b; };

[[cerastes::pure]] int peek() { constexpr int SS::*pm = &SS::b; SS t{1, 2}; int v[1] = {t.*pm}; return v[0] + (gx = 5); }
int main()
{
    gx = 3;
    tick();
    CERASTES_CHECK(gx == 3);
    return gx == 3 ? 0 : 1;
}
