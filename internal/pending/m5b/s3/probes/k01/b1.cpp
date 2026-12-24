#include <cerastes.h>
namespace P { int h(int x) CERASTES_ENSURES(r, r == 1) { return 1; } }
namespace N { using namespace P; CERASTES_LEMMA(void h(long q) { }) }
namespace M { using N::h; int g() CERASTES_ENSURES(r, r == 1) { return h(1); } }
