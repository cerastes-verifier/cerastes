#include <cerastes.h>
struct K { int v; friend int h(K) { return 1; } };
CERASTES_LEMMA(void h(int q) CERASTES_REQUIRES(q > 0) { })
int g() { K k{0}; return h(k); }
