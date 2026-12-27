// expect: rejected incomplete_type_not_allowed @ L12
// mode: c23, c++20
// twin: tests/memory/fnptr_own_struct_contract.c
// Pins: record 0076, behind item 12: a contract type over a structure that the unit never completes is the same error as before, at the operand
// Pre-registered from record 0076 (the amendment) before the run
#include <cerastes.h>
#include <stddef.h>

struct widget;

typedef void widget_fn(struct widget *self)
    CERASTES_REQUIRES(cerastes_owns(*self));  // <- here
