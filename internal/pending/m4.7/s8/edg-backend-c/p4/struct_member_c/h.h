#include <cerastes.h>
#include <stddef.h>
struct s { int x; };
static struct s st;
void bump(void)
    CERASTES_REQUIRES(cerastes_owns(st) && st.x < 100)
    CERASTES_ENSURES(cerastes_owns(st) && st.x == cerastes_old(st.x) + 1);
