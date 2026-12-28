#include "op.h"
struct stack { int top; };
int same(const struct stack *a, const struct stack *b) { return a == b; }
int again(struct stack *s) CERASTES_ENSURES(r, r == 1) { return same(s, s); }
