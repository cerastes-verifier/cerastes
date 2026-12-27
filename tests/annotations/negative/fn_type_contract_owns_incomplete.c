// expect: frontend-error incomplete_type_not_allowed @ L12
// mode: c++20
// twin: tests/memory/fnptr_cell_contract_state.c
// Pins: record 0076, behind item 12 (question 745): C++ only since the pin move; C accepts it, `tests/memory/fnptr_own_struct_contract.c`
#include <cerastes.h>
#include <stddef.h>

struct widget;

// The structure is incomplete here: it needs the type below.
typedef void widget_fn(struct widget *self)
    CERASTES_REQUIRES(cerastes_owns(*self));  // <- here

struct widget {
  widget_fn *on_click;
  int n;
};
