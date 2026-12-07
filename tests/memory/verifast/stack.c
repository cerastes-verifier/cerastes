// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pre-registered from record 0070 items 1, 3 to 8 and the plan's section 4 Part C, before any run: verifies in both modes (the five functions and `main` of VeriFast's tutorial_solutions/stack.c over `nodes(n)`, `stack(s)` and the getters `nodes_count` and `stack_count`)
// Port of VeriFast's tutorial_solutions/stack.c (~/Documents/verifast at 0fb63506) to cerastes (record 0070, M4.5f2). VeriFast, from its source (not a run here): the tutorial's solution; VeriFast's `testsuite.mysh` (lines 438 to 446, stack.c at 443) verifies it with `verifast_both -c -disable_overflow_check`, so no overflow check applies in VeriFast whatever the arithmetic (audit E ran `~/Documents/verifast/bin/verifast`, dated 2026-10-07, its commit not determined, on a copy: no error with or without the flag), and the count is a ghost parameter of its two predicates (a mathematical integer, which no overflow check concerns even without that option, so `count + 1` and `count - 1` are not checked for overflow and `stack_push` needs no bound), `stack_pop` requires `0 < count`, and `stack_dispose` requires `stack(stack, 0)` and closes with `open nodes(_, _)`, which for a count of 0 is the null node
// Adaptation: `#include "stdlib.h"` is `<cerastes.h>`, `<limits.h>` and `<stdlib.h>` (vlibc's contracts); `predicate nodes(struct node *node, int count)` and `predicate stack(struct stack *stack, int count)` carry the count as a parameter, which cerastes's predicates cannot (question 548); they are the predicates `nodes(n)` (nullable, recursive: its body is `n == NULL || (cerastes_owns_block(n) && nodes(n->next) && ...)`) and `stack(s)` and the getters `nodes_count(n)` and `stack_count(s)` (`pure` functions that read the count by induction over the instance, `cerastes_unfolding(nodes(n), n == NULL ? 0 : 1 + nodes_count(n->next))` and `cerastes_unfolding(stack(s), nodes_count(s->head))`); the node case's `0 < count` is not a clause of `nodes`: it follows from the getter's non-null case and its `ensures` `0 <= r`, and the only value clause is the overflow bound that VeriFast's mathematical integers do not need: `nodes_count(n->next) < INT_MAX` (question 550: cerastes checks the `1 + ...` of the getter for overflow, so a list's length is bounded by the predicate and every `fold` of `nodes` proves it, under the new category `fold`); the getters state `CERASTES_ENSURES(r, 0 <= r && r <= INT_MAX)` (a method knows a getter's value only through its `ensures`: record 0070 item 10, S57's D1 and D2); the measure line `CERASTES_DECREASES(nodes(n))` of `nodes_count` is written (question 551 allows either spelling; `stack_count` applies nothing of its own kind and has none); `nodes` has a prototype before `nodes_count` because the getter names it in its `requires` and its `decreases` (P88 (b)); the ghosts `?count` are `cerastes_old_value(stack_count(s))` in the `ensures`; the parameters `stack` and `node` and `create_stack`'s local `stack` are `s` and `n`, since in C a parameter named like its predicate hides it inside the contract (EDG error #109 in C and C++, P88 (f)); `//@ open` and `//@ close` are `CERASTES_UNFOLD` and `CERASTES_FOLD`, `close nodes(0, 0)` being `CERASTES_FOLD(nodes(NULL))` (the argument of a `fold` may be the null constant, P88 (c)); `stack_push` gains `stack_count(s) < INT_MAX` in its `requires` because the getter is a C `int` and the `fold` of `nodes(n)` must prove the clause (VeriFast's `count + 1` is a mathematical integer); `struct stack *create_stack()` and `int main()` are `(void)`, `malloc(...)` is converted by a C cast (C++ needs one), `stack == 0` and `n == 0` are `== NULL`, `if (...) { abort(); }` has its body on separate lines; `stack_dispose`'s `requires stack(stack, 0)` is `stack(s) && stack_count(s) == 0` and its `open nodes(_, _)` is `CERASTES_UNFOLD(nodes(head))` over a local `head = s->head` that is really read (`if (head != NULL) { abort(); }`: after the unfold the leak check sees a null `head`; a `(void)head;` would not do, EDG's #550-D treats it as no use in C++20 and the harness runs warning-free, P88 (f)); the `requires true;` of `create_stack` (line 23) and of `main` (line 72) and the `ensures true;` of `stack_dispose` (line 64) and `main` (line 73) are absent; `CERASTES_CHECK(head == NULL);` before the `if` of `stack_dispose` is VeriFast's emptiness proof at that point: VeriFast proves `head == 0` from `stack(stack, 0)` through `open nodes(_, _)` (without the count the original leaks, as VeriFast reports), and here the check needs `stack_count(s) == 0` of the `requires` (the `if (head != NULL) { abort(); }` after it stays as the native read of `head`)
// Left out: nothing of the program; `stack(stack, count)`'s `0 <= count` is `stack_count`'s `ensures`.
// Line map (this file : VeriFast's):  9 : 1   13 : 3   14 : 4   15 : 5   16 : 6   18 : 8   19 : 9   20 : 10   22 : 14   29 : 15   32 : 14   34 : 15   37 : 17   39 : 18   42 : 17   46 : 18   49 : 22   50 : 24   51 : 25   52 : 26   53 : 27   56 : 28   57 : 29   58 : 30   59 : 31   60 : 32   62 : 34   63 : 35   64 : 36   65 : 37   66 : 38   67 : 39   68 : 40   71 : 41   72 : 42   73 : 43   74 : 44   75 : 45   76 : 46   78 : 48   79 : 49   80 : 50   81 : 51   82 : 52   83 : 53   84 : 54   85 : 55   86 : 56   87 : 57   88 : 58   89 : 59   90 : 60   92 : 62   93 : 63   94 : 65   95 : 66   97 : 67   102 : 68   103 : 69   105 : 71   106 : 74   107 : 75   108 : 76   109 : 77   110 : 78   111 : 79   112 : 80   113 : 81   114 : 82   (no counterpart: 2, 7, 11 to 13, 16, 19 to 21, 23, 33, 47, 61, 64, 70, 72, 73: blank lines, the `/*@ ... @*/` block replaced by the predicates and getters, and the `requires true;` / `ensures true;` clauses)
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

struct stack {
  struct node *head;
};

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PURE int nodes_count(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, 0 <= r && r <= INT_MAX)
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
    CERASTES_ENSURES(r, 0 <= r && r <= INT_MAX)
{
  return cerastes_unfolding(stack(s), nodes_count(s->head));
}

struct stack *create_stack(void)
    CERASTES_ENSURES(r, stack(r) && stack_count(r) == 0)
{
  struct stack *s = (struct stack *)malloc(sizeof(struct stack));
  if (s == NULL) {
    abort();
  }
  s->head = NULL;
  CERASTES_FOLD(nodes(NULL));
  CERASTES_FOLD(stack(s));
  return s;
}

void stack_push(struct stack *s, int value)
    CERASTES_REQUIRES(stack(s) && stack_count(s) < INT_MAX)
    CERASTES_ENSURES(stack(s) && stack_count(s) == cerastes_old_value(stack_count(s)) + 1)
{
  CERASTES_UNFOLD(stack(s));
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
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

void stack_dispose(struct stack *s)
    CERASTES_REQUIRES(stack(s) && stack_count(s) == 0)
{
  CERASTES_UNFOLD(stack(s));
  struct node *head = s->head;
  CERASTES_UNFOLD(nodes(head));
  CERASTES_CHECK(head == NULL);
  if (head != NULL) {
    abort();
  }
  free(s);
}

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
