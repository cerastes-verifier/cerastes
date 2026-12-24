#include <cerastes.h>
#include <type_traits>
extern "C" void tick() CERASTES_ENSURES(true);
static int gx;
struct T { int a; int b; };
static T gt;
[[cerastes::pure]] int peek() { int *const *q = &std::integral_constant<int *, &gt.b>::value; **q = 5; return 0; }
int main() { gt.b = 3; tick(); CERASTES_CHECK(gt.b == 3); return gt.b == 3 ? 0 : 1; }
