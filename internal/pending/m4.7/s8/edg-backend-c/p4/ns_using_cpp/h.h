#include <cerastes.h>
#include <stddef.h>
namespace N { namespace { int slot; } }
using N::slot;
int *where()
    CERASTES_ENSURES(r, r == &slot);
