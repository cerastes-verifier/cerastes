#include <cerastes.h>
#include <stddef.h>

static const int limit = 4;

int measure(void)
    CERASTES_ENSURES(r, 0 <= r && r <= limit);
