#include <cerastes.h>
#include <stddef.h>

namespace {
int slot;
}

int *where()
    CERASTES_ENSURES(r, r == &slot);  // <- here
