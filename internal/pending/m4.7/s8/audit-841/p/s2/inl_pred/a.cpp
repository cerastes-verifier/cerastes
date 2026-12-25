#include "h.h"
void other(void) { struct holder *h = create(); CERASTES_UNFOLD(armed(h)); free(h); }
