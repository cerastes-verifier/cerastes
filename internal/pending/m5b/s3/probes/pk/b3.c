#include <cerastes.h>
struct Y;
CERASTES_LEMMA(void l(int q) { struct __attribute__((packed)) Y *p = 0; })
struct Y { char c; int v; };
int g(void) CERASTES_ENSURES(r, r == 5) { return (int)sizeof(struct Y); }
