// The contract of `widget_set` names the structure that only the file that includes this header completes.
#include <cerastes.h>

struct widget;

void widget_set(struct widget *w, int k)
    CERASTES_REQUIRES(cerastes_owns(*w) && 0 <= k)
    CERASTES_ENSURES(cerastes_owns(*w));
