// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: the port of VeriFast's `tutorial_solutions/byref.c` whole (record 0076 items 13 to 16, question 701): a filter by reference over `nodes(*n)` with `cerastes_owns(*n)` beside it, a call through the pointer of the plain type `int_predicate`, `&node->next` and `&s->head` as the argument of an instance over a place, and the whole program from `create_stack` to `main`. Twins: negative/byref_*.c
// Port of VeriFast's tutorial_solutions/byref.c (VeriFast 0fb63506, 142 lines; not a VeriFast run here)
// Adaptation: (1) `#include "stdlib.h"` is `<cerastes.h>` and `<stdlib.h>`. (2) The predicates `nodes(node, count)` and `stack(stack, count)` carry the count as a parameter, which cerastes's predicates cannot (question 548): they are `nodes(n)` and `stack(s)` with the getters `node_values(n)` and `stack_values(s)` of type `cerastes_seq(int)`, and a count is the `cerastes_seq_len` of one (question 712), so no clause of the predicate bounds it and `stack_push` needs no `requires` that the original lacks; `0 < count &*& node->next |-> ?next &*& node->value |-> ?value &*& malloc_block_node(node)` is `cerastes_owns_block(n)`, `nodes(next, count - 1)` is `nodes(n->next)`, and `0 <= count` follows from the type of a length. (3) A parameter named as its predicate is renamed (in C it would hide the predicate): `stack` is `s`, and `node` is `n` in the predicate and its getter. (4) `count + 1` is `cerastes_seq_len(cerastes_seq_concat(cerastes_seq_of(int, value), <old values>))` and `count - 1` is `cerastes_seq_len(cerastes_seq_drop(<old values>, 1))`: arithmetic on a length of any size would need a stated bound (record 0074 item 6); `stack(result, 0)` is length 0 and `0 < count` is `0 < cerastes_seq_len(stack_values(s))`. (5) `int_predicate` is a plain function type: its `requires true;` and `ensures true;` are absent, `is_int_predicate(p) == true` is `p != NULL` (the pointer meets the type by the type: record 0076 item 3), and `neq_20` is written without `//@ : int_predicate`. (6) `*n |-> ?node` is `cerastes_owns(*n)` and `nodes(node, _)` is `nodes(*n)`, an instance over the place (item 13); the binding `?node` is the local `node = *n`, `open nodes(node, _)` is `CERASTES_UNFOLD(nodes(node))`, `close nodes(node, count + 1)` is `CERASTES_FOLD(nodes(node))`, and `&(*n)->next` is `&node->next` (item 15: `&(*n)->next` is refused). `nodes_filter` states no count, as VeriFast's does not. (7) `CERASTES_DECREASES` on `nodes_filter` and `nodes_dispose`: cerastes proves termination. (8) An argument of a function whose contract holds an instance is a constant or an unmarked local (record 0069 item 4), so `nodes_dispose(n->next)` and `nodes_dispose(stack->head)` read a local first. (9) `close nodes(0, 0)` is `CERASTES_FOLD(nodes(NULL))`; the tests against 0 are `== NULL` and `!= NULL`; `malloc` is converted by a C cast (C++ needs one); `create_stack()` and `main()` are `(void)`; the `requires true;` and `ensures true;` clauses are absent; `if (stack == 0) { abort(); }` has its body on separate lines
// Left out: of the program's functions nothing. Of its ghost text: `open node_next(node, _)` and `close node_next(node, next)` (lines 74 and 77) and `open stack_head(stack, _)` and `close stack_head(stack, head)` (95 and 98): VeriFast's chunk of one field, where cerastes matches the cell of `&node->next` and of `&s->head` itself; the `assert` of lines 76 and 97 (they bind names that nothing here uses); `open nodes(next, count)` with `close nodes(next, count)` (78, 79) and `open nodes(head, count)` with `close nodes(head, count)` (99, 100): VeriFast learns `0 <= count` from them, and a length is not negative by its type
// Line map (this file : VeriFast's):  9 : 1   10 : 1   12 : 3   13 : 4   14 : 5   15 : 6   17 : 8   18 : 9   19 : 10   21 : 14   23 : 14   24 : 14   25 : 14   26 : 14   27 : 15   28 : 14   30 : 14   31 : 14   32 : 15   33 : 14   35 : 17   36 : 17   37 : 18   38 : 17   40 : 17   41 : 17   42 : 17   43 : 18   44 : 17   46 : 22   47 : 24   48 : 25   49 : 26   50 : 27   51 : 27   52 : 27   53 : 28   54 : 29   55 : 30   56 : 31   57 : 32   59 : 34   60 : 35   61 : 36   62 : 37   63 : 38   64 : 39   65 : 40   66 : 40   67 : 40   68 : 41   69 : 42   70 : 43   71 : 44   72 : 45   73 : 46   75 : 48   76 : 49   77 : 50   78 : 51   79 : 52   80 : 53   81 : 54   82 : 55   83 : 56   84 : 57   85 : 58   86 : 59   87 : 60   89 : 62   91 : 66   92 : 67   93 : 68   95 : 69   96 : 70   97 : 67   98 : 71   99 : 72   100 : 73   101 : 75   102 : 80   103 : 81   104 : 82   105 : 83   106 : 84   107 : 85   108 : 86   109 : 87   110 : 88   112 : 90   113 : 91   114 : 92   115 : 93   116 : 94   117 : 96   118 : 101   119 : 102   121 : 104   122 : 105   124 : 107   125 : 108   126 : 109   127 : 110   128 : 110   129 : 111   130 : 112   131 : 113   133 : 115   134 : 116   135 : 118   136 : 119   137 : 120   138 : 120   139 : 121   140 : 122   142 : 124   143 : 127   144 : 128   145 : 129   147 : 131   148 : 134   149 : 135   150 : 136   151 : 137   152 : 138   153 : 139   154 : 140   155 : 141   156 : 142   (lines of this file with no VeriFast line: 94 (`CERASTES_DECREASES(cerastes_seq_len(node_values(*n)))`), 123 (`CERASTES_DECREASES(cerastes_seq_len(node_values(n)))`))   (VeriFast lines with code or text and no line here: 12, 20, 23, 63, 64, 74, 76, 77, 78, 79, 95, 97, 98, 99, 100, 106, 117, 125, 126, 132, 133; blank lines apart)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

struct stack {
  struct node *head;
};

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PURE cerastes_seq(int) node_values(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_DECREASES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? cerastes_seq_empty(int) : cerastes_seq_concat(cerastes_seq_of(int, n->value), node_values(n->next)));
}

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}

CERASTES_PREDICATE bool stack(struct stack *s)
{
  return cerastes_owns_block(s) && nodes(s->head);
}

CERASTES_PURE cerastes_seq(int) stack_values(struct stack *s)
    CERASTES_REQUIRES(stack(s))
{
  return cerastes_unfolding(stack(s), node_values(s->head));
}

void count_nonnull(struct node *n)
    CERASTES_REQUIRES(nodes(n) && n != NULL)
    CERASTES_ENSURES(nodes(n) && 0 < cerastes_seq_len(node_values(n)))
{
}

void count_null(struct node *n)
    CERASTES_REQUIRES(nodes(n) && n == NULL)
    CERASTES_ENSURES(nodes(n) && cerastes_seq_len(node_values(n)) == 0)
{
}

void count_any(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(nodes(n) && 0 < cerastes_seq_len(node_values(n)))
{
}

struct stack *create_stack(void)
    CERASTES_ENSURES(r, stack(r) && cerastes_seq_len(stack_values(r)) == 0)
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
    CERASTES_REQUIRES(stack(s))
    CERASTES_ENSURES(stack(s) && cerastes_seq_len(stack_values(s)) == cerastes_seq_len(cerastes_seq_concat(cerastes_seq_of(int, value), cerastes_old_value(stack_values(s)))))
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
    CERASTES_REQUIRES(stack(s) && 0 < cerastes_seq_len(stack_values(s)))
    CERASTES_ENSURES(r, stack(s) && cerastes_seq_len(stack_values(s)) == cerastes_seq_len(cerastes_seq_drop(cerastes_old_value(stack_values(s)), 1)))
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

typedef bool int_predicate(int x);

void nodes_filter(struct node **n, int_predicate *p)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n) && p != NULL)
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n))
    CERASTES_DECREASES(cerastes_seq_len(node_values(*n)))
{
  if (*n != NULL) {
    struct node *node = *n;
    CERASTES_UNFOLD(nodes(node));
    bool keep = p((*n)->value);
    if (keep) {
      nodes_filter(&node->next, p);
      CERASTES_FOLD(nodes(node));
    } else {
      struct node *next = (*n)->next;
      free(*n);
      *n = next;
      nodes_filter(n, p);
    }
  }
}

void stack_filter(struct stack *s, int_predicate *p)
    CERASTES_REQUIRES(stack(s) && p != NULL)
    CERASTES_ENSURES(stack(s))
{
  CERASTES_UNFOLD(stack(s));
  nodes_filter(&s->head, p);
  CERASTES_FOLD(stack(s));
}

void nodes_dispose(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_DECREASES(cerastes_seq_len(node_values(n)))
{
  CERASTES_UNFOLD(nodes(n));
  if (n != NULL) {
    struct node *next = n->next;
    nodes_dispose(next);
    free(n);
  }
}

void stack_dispose(struct stack *s)
    CERASTES_REQUIRES(stack(s))
{
  CERASTES_UNFOLD(stack(s));
  struct node *head = s->head;
  nodes_dispose(head);
  free(s);
}

bool neq_20(int x)
{
  return x != 20;
}

int main(void)
{
  struct stack *s = create_stack();
  stack_push(s, 10);
  stack_push(s, 20);
  stack_push(s, 30);
  stack_filter(s, neq_20);
  stack_dispose(s);
  return 0;
}
