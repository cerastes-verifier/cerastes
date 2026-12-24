#include <cerastes.h>
CERASTES_LEMMA(void l(int q) {
#pragma pack(1)
})
struct Y { char c; int v; };
int g(void) CERASTES_ENSURES(r, r == 5) { return (int)sizeof(struct Y); }
