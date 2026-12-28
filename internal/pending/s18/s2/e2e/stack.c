#include "stack.h"
#include <stdlib.h>
struct stack { int top; };
void stack_free(struct stack *s) { free(s); }
int same(const struct stack *a, const struct stack *b) { return a == b; }
