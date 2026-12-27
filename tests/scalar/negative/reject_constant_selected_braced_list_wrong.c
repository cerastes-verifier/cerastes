// expect: rejected cerastes-unsupported_expression @ L13
// expect: rejected cerastes-unsupported_expression @ L14
// expect: rejected cerastes-unsupported_expression @ L15
// mode: c23
// c-only: `__builtin_choose_expr` and `_Generic` are C
// twin: tests/scalar/constant_written_forms.c
// Pins: record 0084 C1 (e): a member that is read through a list whose outer container a selection picked: the inner lists and their numbers hold "a literal", the container around them does not (the values are true: fail closed)
#include <cerastes.h>

struct P { int a; int b; };
struct Q { struct P p; int c; };

static const struct Q chosen = { __builtin_choose_expr(sizeof(long) == 8, (struct P){8, 9}, (struct P){10, 11}), 12 };  // <- here
static const struct Q generic = { _Generic(0, int: (struct P){8, 9}, default: (struct P){10, 11}), 12 };  // <- here
static const struct Q nested = { __builtin_choose_expr(sizeof(long) == 8, __builtin_choose_expr(sizeof(int) == 4, (struct P){8, 9}, (struct P){10, 11}), (struct P){1, 2}), 12 };  // <- here

int of_chosen(void) CERASTES_ENSURES(r, r == 8) { return chosen.p.a; }
int of_generic(void) CERASTES_ENSURES(r, r == 8) { return generic.p.a; }
int of_nested(void) CERASTES_ENSURES(r, r == 8) { return nested.p.a; }
