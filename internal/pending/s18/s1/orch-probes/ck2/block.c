#include "/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/tests/memory/headers/own_text_structure_owned.h"
struct widget { int n; };
void widget_set(struct widget *w) OWN_TEXT_OWNED(w) { w->n = 1; }
int main(void) { struct widget v = {0}; widget_set(&v); return 0; }
