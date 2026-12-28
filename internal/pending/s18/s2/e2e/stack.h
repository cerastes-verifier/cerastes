#pragma once
#include <cerastes.h>
struct stack;
void stack_free(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s));
int same(const struct stack *a, const struct stack *b) CERASTES_ENSURES(r, r == (a == b));
