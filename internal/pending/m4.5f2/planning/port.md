# M4.5f2 planning: the hand-port of VeriFast's `stack.c`, `sum.c` and `popn.c` (2026-12-06)

Written by the planner from `~/Documents/verifast/tutorial_solutions/{stack,sum,popn}.c` (VeriFast at `0fb63506`) to
derive the forms the plan (`.claude/plans/m4-5f2-recursive-predicates.md`) builds; it is the program the three ports
are cut from (Parts C and E), not a test: nothing here was compiled or verified. The plan's probe P88 (b), (c) and
(f) may change the prototype, the null `fold` and details of the native build; where the plan or record 0070 and this
file differ, they are later. The ports' Adaptations beyond the comments below: `#include "stdlib.h"` is
`<cerastes.h>`, `<limits.h>` and `<stdlib.h>`; VeriFast's `nodes(node, count)` and `stack(stack, count)` carry the count
as a parameter, which is the getters `nodes_count` and `stack_count` here (question 550: the bound `nodes_count(n->next)
< INT_MAX` is a value clause of `nodes`), and the ghosts `?count` are `cerastes_old_value(…)`; the parameters `stack`
and `nodes` are `s` and `n`, because in C a parameter hides the predicate of the same name inside the contract;
`open`/`close` are `CERASTES_UNFOLD`/`CERASTES_FOLD`; the sums are `long long` with a bound in the `ensures`, because
cerastes checks `result += nodes->value` for overflow (VeriFast's default options report such an addition, as
`tests/memory/verifast/cell.c`'s header records for `c->x += v`; not re-run here: the port's header states what
VeriFast does on `sum.c`).

`popn.c` whole (it holds every function of `sum.c`); `sum.c` is this without `stack_popn`; `stack.c` is this
without `stack_popn`, `stack_is_empty` and the two sums, with its own `stack_dispose` as noted. The measure line of
`nodes_count` may be left out (question 551); P88 (b), (c) and (f) may change the prototype, the null `fold` and
details of the native build.

```c
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node { struct node *next; int value; };
struct stack { struct node *head; };

CERASTES_PREDICATE bool nodes(struct node *n);            /* prototype: the getter below names it */

CERASTES_PURE int nodes_count(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, 0 <= r)
    CERASTES_DECREASES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : 1 + nodes_count(n->next));
}

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && nodes_count(n->next) < INT_MAX);
}

CERASTES_PREDICATE bool stack(struct stack *s)
{
  return cerastes_owns_block(s) && nodes(s->head);
}

CERASTES_PURE int stack_count(struct stack *s)
    CERASTES_REQUIRES(stack(s))
    CERASTES_ENSURES(r, 0 <= r)
{
  return cerastes_unfolding(stack(s), nodes_count(s->head));
}

struct stack *create_stack(void)
    CERASTES_ENSURES(r, stack(r) && stack_count(r) == 0)
{
  struct stack *s = (struct stack *)malloc(sizeof(struct stack));
  if (s == NULL) { abort(); }
  s->head = NULL;
  CERASTES_FOLD(nodes(NULL));                             /* close nodes(0, 0) */
  CERASTES_FOLD(stack(s));
  return s;
}

void stack_push(struct stack *s, int value)
    CERASTES_REQUIRES(stack(s) && stack_count(s) < INT_MAX)   /* Adaptation: the bound */
    CERASTES_ENSURES(stack(s) && stack_count(s) == cerastes_old_value(stack_count(s)) + 1)
{
  CERASTES_UNFOLD(stack(s));
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) { abort(); }
  n->next = s->head;
  n->value = value;
  s->head = n;
  CERASTES_FOLD(nodes(n));
  CERASTES_FOLD(stack(s));
}

int stack_pop(struct stack *s)
    CERASTES_REQUIRES(stack(s) && 0 < stack_count(s))
    CERASTES_ENSURES(r, stack(s) && stack_count(s) == cerastes_old_value(stack_count(s)) - 1)
{
  CERASTES_UNFOLD(stack(s));
  struct node *head = s->head;
  CERASTES_UNFOLD(nodes(head));
  int result = head->value;
  s->head = head->next;
  free(head);
  CERASTES_FOLD(stack(s));
  return result;
}

void stack_popn(struct stack *s, int n)
    CERASTES_REQUIRES(stack(s) && 0 <= n && n <= stack_count(s))
    CERASTES_ENSURES(stack(s) && stack_count(s) == cerastes_old_value(stack_count(s)) - n)
{
  int i = 0;
  CERASTES_INVARIANT(stack(s) && 0 <= i && i <= n && stack_count(s) == cerastes_old_value(stack_count(s)) - i)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    stack_pop(s);
    i++;
  }
}

void stack_dispose(struct stack *s)                       /* sum.c's and popn.c's */
    CERASTES_REQUIRES(stack(s))
{
  CERASTES_UNFOLD(stack(s));
  struct node *n = s->head;
  CERASTES_INVARIANT(nodes(n))
  CERASTES_DECREASES(nodes_count(n))                      /* Adaptation: every loop has a measure */
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    struct node *next = n->next;
    free(n);
    n = next;
  }
  CERASTES_UNFOLD(nodes(n));                              /* open nodes(0, _) */
  free(s);
}
/* stack.c's: requires(stack(s) && stack_count(s) == 0); UNFOLD(stack(s)); a local `head = s->head` with
   `(void)head;` (VeriFast's `open nodes(_, _)` names no pointer); UNFOLD(nodes(head)); free(s); */

int main(void)
{
  struct stack *s = create_stack();
  stack_push(s, 10);
  stack_push(s, 20);
  stack_pop(s);
  stack_pop(s);
  stack_dispose(s);
  return 0;
}

bool stack_is_empty(struct stack *s)
    CERASTES_REQUIRES(stack(s))
    CERASTES_ENSURES(r, stack(s) && stack_count(s) == cerastes_old_value(stack_count(s)) && r == (stack_count(s) == 0))
{
  CERASTES_UNFOLD(stack(s));
  struct node *head = s->head;
  (void)head;                                             /* Adaptation: natively only annotations read it */
  CERASTES_UNFOLD(nodes(head));
  bool result = s->head == NULL;
  CERASTES_FOLD(nodes(head));
  CERASTES_FOLD(stack(s));
  return result;
}

long long nodes_get_sum(struct node *n)                   /* Adaptation: int -> long long; `nodes` -> `n` */
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, nodes(n) && nodes_count(n) == cerastes_old_value(nodes_count(n))
                        && (long long)INT_MIN * nodes_count(n) <= r && r <= (long long)INT_MAX * nodes_count(n))
    CERASTES_DECREASES(nodes_count(n))                    /* Adaptation: a recursion has a measure */
{
  long long result = 0;
  CERASTES_UNFOLD(nodes(n));
  if (n != NULL) {
    struct node *next = n->next;                          /* Adaptation: the argument is a variable */
    result = nodes_get_sum(next);
    result += n->value;
  }
  CERASTES_FOLD(nodes(n));
  return result;
}

long long stack_get_sum(struct stack *s)
    CERASTES_REQUIRES(stack(s))
    CERASTES_ENSURES(r, stack(s) && stack_count(s) == cerastes_old_value(stack_count(s)))
{
  CERASTES_UNFOLD(stack(s));
  struct node *head = s->head;                            /* Adaptation: the argument is a variable */
  long long result = nodes_get_sum(head);
  CERASTES_FOLD(stack(s));
  return result;
}
```
