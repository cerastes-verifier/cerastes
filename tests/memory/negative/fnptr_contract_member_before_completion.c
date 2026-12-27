// expect: rejected ptr_or_ref_to_incomplete_type @ L12
// mode: c23
// c-only: C++ reports this program at the whole-structure operand first (question 1019)
// twin: tests/memory/fnptr_own_struct_contract.c
// Pins: record 0076, behind item 12: a member of the structure is not opened by the flag: `self->n` before the completion is still an error (question 1019)
// Pre-registered from record 0076 (the amendment) before the run
#include <cerastes.h>

struct widget;

typedef void widget_fn(struct widget *self)
    CERASTES_REQUIRES(cerastes_owns(*self) && self->n > 0);  // <- here

struct widget {
  widget_fn *on_click;
  int n;
};
