// expect: error permission @ L21
// mode: c23, c++20
// twin: tests/memory/own_list_borrow.c
// Pins: (the program is CORRECT and is reported: it returns the value it reads) 0071 listed limit "a dereference that item 6 does not name" (pin, home M8; DECISION O2; Audit D N4): a dereference through a comma pointer expression, `(c = 1, n)->value`, gets no inserted `unfold` and fails closed with the ordinary `permission` error at the read (a local, `struct node *k = (c = 1, n); k->value`, mends it)
// Pre-registered from record 0071 item 6 and DECISION O2 and Audit D's probe p/e_comma_ptr_instance.c (permission), before any run in the suite; one error: `permission` at the read
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int first(struct node *n, int c)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  if (n == NULL) {
    return 0;
  }
  int v = (c = 1, n)->value;  // <- here
  if (c != 1) {
    abort();
  }
  return v;
}
