// expect: rejected cerastes-unsupported_annotation @ L28
// expect: rejected cerastes-unsupported_annotation @ L39
// expect: rejected cerastes-unsupported_annotation @ L49
// expect: rejected cerastes-unsupported_annotation @ L63
// mode: c23, c++20
// twin: tests/memory/own_list_loop_dispose.c
// Pins: 0071 item 5 ('over a pointer variable `v`') and the reader's pins at a loop (home M8): the spelling over a LOAD (`s->head`: the list member itself), over a global node pointer, a second instance over one variable (one instance per variable: the liveness cell would be held twice) and over a variable whose address is taken: `unsupported_annotation` at the invariant clause. (The marked `ref_to_uninit` local of the reader's list is not drafted: it needs the marker syntax; see the report)
// Pre-registered from record 0071 item 5, before any run; four rejections: `unsupported_annotation` at each invariant clause (UNSURE: the tag of the address-taken case)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

struct node *g;

void spelling_load(struct stack *s, int k)
    CERASTES_REQUIRES(cerastes_owns_block(s) && 0 <= k && k <= 10)
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  int i = 0;
  CERASTES_INVARIANT((s->head == NULL || cerastes_owns_block(s->head)) && 0 <= i && i <= k)  // <- here
  CERASTES_DECREASES(k - i)
  while (i < k) {
    i++;
  }
}

void spelling_global(int k)
    CERASTES_REQUIRES(0 <= k && k <= 10)
{
  int i = 0;
  CERASTES_INVARIANT((g == NULL || cerastes_owns_block(g)) && 0 <= i && i <= k)  // <- here
  CERASTES_DECREASES(k - i)
  while (i < k) {
    i++;
  }
}

void spelling_twice(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT((n == NULL || cerastes_owns_block(n)) && (n == NULL || cerastes_owns_block(n)))  // <- here
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
}

void spelling_address_taken(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  struct node **pp = &n;
  *pp = n;
  int i = 0;
  CERASTES_INVARIANT((n == NULL || cerastes_owns_block(n)) && 0 <= i && i <= 3)  // <- here
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i++;
  }
}
