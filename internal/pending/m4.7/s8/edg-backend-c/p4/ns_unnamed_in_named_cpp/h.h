#include <cerastes.h>
#include <stddef.h>
namespace N { namespace { int slot; } }
int *where()
    CERASTES_ENSURES(r, r == &N::slot);
