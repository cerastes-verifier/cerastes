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
struct SG { int *p; };
using GC = std::integral_constant<SG, SG{&gx}>;
[[cerastes::pure]] int h(const SG &s) { *s.p = 5; return 0; }
[[cerastes::pure]] int peek() { return h(GC::value); }
int main()
{
    gx = 3;
    tick();
    CERASTES_CHECK(gx == 3);
    return gx == 3 ? 0 : 1;
}
