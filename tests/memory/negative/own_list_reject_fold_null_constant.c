// expect: rejected cerastes-unsupported_annotation @ L20
// mode: c23, c++20
// twin: tests/memory/own_list_unfold_written.c
// Pins: 0071 item 9 (home M8): a written `CERASTES_FOLD(cerastes_owns_block(NULL))` over a list node: item 9's argument is a pointer variable, no null constant (record 0070 item 6 allows it for a predicate; the list's null instance is made by cerastes): `unsupported_annotation` at the `fold`
// Pre-registered from record 0071 item 9, before any run; one rejection at the `fold`
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void fold_null(void)
{
  CERASTES_FOLD(cerastes_owns_block(NULL));  // <- here
}
