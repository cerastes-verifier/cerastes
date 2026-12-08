// expect: error leak @ L48
// mode: c23, c++20
// twin: tests/memory/own_list_loop_return_two_deep.c
// Pins: 0071 items 8 and 12 (Audit C SF2, probe ret2.c `ret_inner_frame`): the same `return` out of two nested loops, but the outer body's block `q` is freed only AFTER the inner loop: at the `return` the intermediate frame still holds it, and the function's end rows find it: `leak` (a `return` in a predicate loop reports at the function's closing brace, the same row as own_list_loop_return_open_leak.c)
// Pre-registered: record 0071 items 8 and 12, before any run; one error: `leak` at the function's closing brace (UNSURE: the line; own_list_loop_return_open_leak.c's first-run correction put it there; and that the back edge adds no second leak: the path through `return` never reaches the back edge)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void ret_two_deep(int k)
    CERASTES_REQUIRES(k >= 0)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    int *q = (int *)malloc(sizeof(int));
    if (q == NULL) {
      abort();
    }
    *q = 1;
    struct node *m = (struct node *)malloc(sizeof(struct node));
    if (m == NULL) {
      abort();
    }
    m->next = NULL;
    m->value = 0;
    CERASTES_INVARIANT(m == NULL || cerastes_owns_block(m))
    while (m != NULL) {
      struct node *next = m->next;
      free(m);
      m = next;
      if (m == NULL) {
        return;
      }
    }
    free(q);
    i++;
  }
}  // <- here
