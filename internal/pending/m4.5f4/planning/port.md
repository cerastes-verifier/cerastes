# M4.5f4 planning: the consumer program (2026-12-07)

The hand-written consumer of M4.5f4 (`.claude/plans/m4-5f4-recursive-owning-fields.md`, §1): VeriFast's
`tutorial_solutions/stack.c` rewritten with ownership on the fields (the owner's form of questions 552 and 554, the
program of question 555). It was not compiled or verified at the planning: probe P89 (d) builds it natively, spike
S58 (a) verifies its hand-written Viper, and Part D files it as `tests/memory/own_list_stack.c`. The annotations are
only the contracts and the loop's invariant; every `fold` and `unfold` is inserted, and the loops' measures are
implied (the tutorial also shows the written forms).

```c
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

struct stack *create_stack(void)
    CERASTES_ENSURES(r, cerastes_owns_block(r) && r->head == NULL)
{
  struct stack *s = (struct stack *)malloc(sizeof(struct stack));
  if (s == NULL) {
    abort();
  }
  s->head = NULL;
  return s;
}

void stack_push(struct stack *s, int value)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(cerastes_owns_block(s) && s->head != NULL)
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = s->head;
  n->value = value;
  s->head = n;
}

int stack_pop(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  struct node *head = s->head;
  int result = head->value;
  s->head = head->next;
  free(head);
  return result;
}

void nodes_dispose(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  while (n != NULL)
      CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  {
    struct node *next = n->next;
    free(n);
    n = next;
  }
}

void stack_dispose(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
{
  struct node *n = s->head;
  while (n != NULL)
      CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  {
    struct node *next = n->next;
    free(n);
    n = next;
  }
  free(s);
}

int main(void)
{
  struct stack *s = create_stack();
  stack_push(s, 10);
  stack_push(s, 20);
  stack_pop(s);
  stack_dispose(s);
  return 0;
}
```

## What each function needs (the plan's §2, by item)

- **`create_stack`.** The `ensures` site over the result closes with the list instance over `r->head` (item 4). At
  the `return` the instance over a null `s->head` is folded on demand, with no row (item 8). The store of `NULL`
  has no value-rule row.
- **`stack_push`.** `n->next = s->head` passes the value rule by its second disjunct: the function holds the list
  `s->head` owns (item 7). `s->head = n` passes it by the first (the block `malloc` gave). At the function's end the
  list over `s->head` (now `n`) is not held: the fold on demand folds `n`'s node over the old list, one node deep
  (item 8). The separation row holds: `n`'s block is not `s`'s.
- **`stack_pop`.** Before `int result = head->value;` the reader inserts the `unfold` of the list `head` owns (item
  6); the guard's cell test keeps the two later dereferences of `head` from opening anything. `s->head =
  head->next` passes the value rule by the second disjunct. `free(head)` finds the block whole. The `return` needs
  no fold. Without `s->head = head->next` the return's fold fails (`permission`) and the rest is a `leak`.
- **`nodes_dispose`.** Its `requires` is the list instance over the parameter (item 5), so the function holds no
  atom and the loop is record 0070's predicate loop as built, with `n` its holder. The inserted `unfold` stands
  before `struct node *next = n->next;`. The measure is implied: `decreases P(n)` (item 10). At the function's end
  the null instance left by the loop is exempt (item 12).
- **`stack_dispose`.** The same loop in a function whose `requires` holds the block site over `s` (item 11): the
  loop does not use `s`, so the site stays in the frame and `free(s)` after the loop finds the block whole. At the
  loop's entry the list over `n` is the one the `requires` gave over `s->head`. Without the loop, `free(s)` leaves
  the list held: a `leak` at the function's end.
- **`main`.** Every call stands alone with variable or constant arguments (record 0069 item 4). `stack_pop`'s
  `s->head != NULL` follows from `stack_push`'s `ensures`. A second `stack_pop` could not be shown legal: a list
  owned through fields has no length (a getter over it is M8), which is why the port pops once.

## Not in the program, by design

- No structure variable (`struct stack st;`), no `owning` local and no `CERASTES_OWNING` on a function: item 3
  refuses them (M8).
- No function over the result of node type (`r == NULL || cerastes_owns_block(r)`): M4.5f5.
- No loop that walks the list and keeps it (a length, a search): it needs segments (M4.5f3) and reports `leak`.
