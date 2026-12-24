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
struct SG { int *p; };
struct SS2 { SG g; int k; };
[[cerastes::pure]] int peek() { constexpr struct SS2 z{{&gx}, 1}; *z.g.p = 5; return 0; }
int main()
{
    gx = 3;
    tick();
    CERASTES_CHECK(gx == 3);
    return gx == 3 ? 0 : 1;
}
