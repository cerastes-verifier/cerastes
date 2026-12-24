#include <cerastes.h>
CERASTES_LEMMA(void l(int q) { extern _Alignas(64) int v; })
extern int v;
int g(void) CERASTES_ENSURES(r, r == 1) { return 1; }
