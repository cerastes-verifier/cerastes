#include <cerastes.h>
#include <stddef.h>
namespace N { static int slot; }
int *where()
    CERASTES_ENSURES(r, r == &N::slot);
