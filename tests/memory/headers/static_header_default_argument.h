#include "static_header_default_argument_spec.h"

int get(void)
    CERASTES_ENSURES(r, ok(r));  // <- here
