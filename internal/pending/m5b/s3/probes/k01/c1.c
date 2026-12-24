#include <cerastes.h>
int g(void) { return b(1); }
CERASTES_LEMMA(void b(int x) { })
