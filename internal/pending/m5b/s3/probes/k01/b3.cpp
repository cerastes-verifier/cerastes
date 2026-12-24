#include <cerastes.h>
namespace P { int h(int x) CERASTES_ENSURES(r, r == 1) { return 1; } }
using namespace P;
CERASTES_LEMMA(void h(int *q) { })
namespace M { int h(double x) CERASTES_ENSURES(r, r == 2) { return 2; } using ::h; int g() CERASTES_ENSURES(r, r == 2) { return h(1); } }
