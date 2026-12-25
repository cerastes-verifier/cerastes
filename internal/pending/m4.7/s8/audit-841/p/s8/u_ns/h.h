#include <cerastes.h>
#include <stddef.h>
namespace app { struct { int x; } slot; }
void bump(void)
    CERASTES_REQUIRES(cerastes_owns(app::slot) && app::slot.x < 100)
    CERASTES_ENSURES(cerastes_owns(app::slot) && app::slot.x == cerastes_old(app::slot.x) + 1);
