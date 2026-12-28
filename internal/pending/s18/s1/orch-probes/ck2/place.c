#include "place.h"
struct widget { int n; };
void widget_set(struct widget *w) OWNS_PLACE(*w) { w->n = 1; }
int main(void) { struct widget v = {0}; widget_set(&v); return 0; }
