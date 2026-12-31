#include <cerastes.h>
#include <stdlib.h>
typedef void click(void);
struct w { click *on_click; int count; };
CERASTES_PREDICATE bool idle(struct w *w) { return cerastes_owns_block(w) && w->on_click == NULL; }
CERASTES_PURE int armed_count(struct w *w) CERASTES_REQUIRES(idle(w)) { return cerastes_unfolding(idle(w), w->on_click != NULL ? w->count : 0); }
void f(struct w *w) CERASTES_REQUIRES(idle(w) && armed_count(w) == 0) CERASTES_ENSURES(idle(w)) { }
