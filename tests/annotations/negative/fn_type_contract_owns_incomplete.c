// expect: frontend-error incomplete_type_not_allowed @ L12
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_contract_state.c
// Pins: record 0076 item 9, a stated limit: a contract type cannot own the structure it is a member of: `cerastes_owns(*self)` in the typedef needs the complete structure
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
