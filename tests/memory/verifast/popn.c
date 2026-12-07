// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pre-registered from record 0070 items 1, 3 to 12 and the plan's section 5 Part E, before any run: verifies in both modes (the functions of VeriFast's tutorial_solutions/popn.c over `nodes(n)`, `stack(s)` and the getters `nodes_count` and `stack_count`; `stack_dispose`'s loop is Part D's predicate loop and `tests/memory/pred_loop_dispose.c` models it, `stack_popn`'s loop is `tests/memory/pred_loop_popn.c`'s). UNSURE (not decided by the record, to settle at the first run): (a) `stack_is_empty`'s `ensures` `r == (stack_count(s) == 0)`: whether the reader takes an equality of a `bool` with a comparison over a getter application and whether Silicon proves it from the folded instance; (b) `nodes_get_sum`: the measure `nodes_count(n)` at the recursive call (item 12), the `fold` row of the value clause after the call, and the `long long` bound arithmetic through the getter's `ensures`; (c) `stack_get_sum`'s `r` that no clause reads
// Port of VeriFast's tutorial_solutions/popn.c (~/Documents/verifast at 0fb63506) to cerastes (record 0070, M4.5f2). VeriFast, from its source and its testsuite (not a run here): the tutorial's solution; `testsuite.mysh` line 446 verifies `popn.c` with `-disable_overflow_check` (the `int` sum overflows otherwise); audit E ran `~/Documents/verifast/bin/verifast` (dated 2026-10-07, its commit not determined) on copies of `sum.c` and `popn.c`: default options report "Potential arithmetic underflow. (Cannot prove INT_MIN <= (result + value).)" at (55,16-18) and `-disable_overflow_check` reports no error; the count is a ghost parameter of its two predicates (a mathematical integer, so `count + 1` and `count - 1` are not checked for overflow and `stack_push` needs no bound), `stack_pop` requires `0 < count`, and `stack_dispose` loops over `nodes(n, _)` and ends with `open nodes(0, _)`
// Adaptation: (1) `#include "stdlib.h"` is `<cerastes.h>`, `<limits.h>` and `<stdlib.h>` (vlibc's contracts). (2) The `/*@ ... @*/` block (lines 12 to 20): `predicate nodes(struct node *node, int count)` and `predicate stack(struct stack *stack, int count)` carry the count as a parameter, which cerastes's predicates cannot (question 548); they are the predicates `nodes(n)` and `stack(s)` and the getters `nodes_count(n)` and `stack_count(s)`, exactly as in `tests/memory/verifast/stack.c` (its Adaptation gives the reasons: the null guard of `nodes`, the value clause `nodes_count(n->next) < INT_MAX` of question 550, the getters' `ensures` `0 <= r && r <= INT_MAX`, the measure line of `nodes_count`, the prototype of `nodes`); the count clauses `0 < count` and `0 <= count` of VeriFast's predicates are the getters' `ensures`. (3) A parameter named like its predicate is renamed, since in C a parameter hides the predicate inside the contract (EDG error #109): `stack` and `node` are `s` and `n`, `nodes_get_sum`'s `nodes` is `n`, `create_stack`'s local `stack` is `s`. (4) The ghosts `?count` are `cerastes_old_value(stack_count(s))` (`cerastes_old_value(nodes_count(n))` in `nodes_get_sum`) in the `ensures`; `stack(stack, count)` there is `stack(s) && stack_count(s) == cerastes_old_value(stack_count(s))`, `count + 1` and `count - 1` are that value plus or minus one, `stack(stack, _)` is `stack(s)`, and `result` is `r`. (5) `//@ open` and `//@ close` are `CERASTES_UNFOLD` and `CERASTES_FOLD`, `close nodes(0, 0)` being `CERASTES_FOLD(nodes(NULL))` (the argument of a `fold` may be the null constant, P88 (c)); `open nodes(0, _)` after `stack_dispose`'s loop is `CERASTES_UNFOLD(nodes(n))` over the pointer `n`, which is null there. (6) `create_stack()` and `main()` are `(void)`, `malloc(...)` is converted by a C cast (C++ needs one), `stack == 0`, `n == 0` and `nodes != 0` are `== NULL` and `!= NULL`, `stack->head = 0` is `s->head = NULL` and `while (n != 0)` is `while (n != NULL)`, `if (...) { abort(); }` has its body on separate lines, and the `requires true;` and `ensures true;` clauses of `create_stack`, `stack_dispose` and `main` are absent. (7) `int nodes_get_sum` and `int stack_get_sum` return `long long` and `nodes_get_sum`'s `int result` is `long long result`, because cerastes checks `result += nodes->value` for overflow and an `int` sum of `int` values may overflow (VeriFast's `testsuite.mysh` gives `-disable_overflow_check` to every line of tutorial_solutions from 439 to 460 except overflow.c at 453); the `ensures` of `nodes_get_sum` states the bound `(long long)INT_MIN * nodes_count(n) <= r && r <= (long long)INT_MAX * nodes_count(n)` that makes the `+=` provable (the count is at most `INT_MAX`, so the product fits a `long long`); `stack_get_sum`'s `result` is `long long` too (`long long result = nodes_get_sum(head);`) and its `ensures` states no bound on `r`, as VeriFast's states none. (8) `nodes_get_sum` gains `CERASTES_DECREASES(nodes_count(n))` (a recursion has a measure; record 0070 item 12), and its recursive call's argument `nodes->next` goes through a local `next` (an argument that is not a variable is refused); `stack_get_sum`'s `stack->head` goes through a local `head` for the same reason. (9) `stack_is_empty`: `bool result = stack->head == 0;` is `bool result = head == NULL;` over the local `head`: with `stack->head` the local would be read only by annotations, which expand to nothing natively, and `-Wall -Wextra -Werror` refuses an unused variable (`(void)head;` is no use in C++20, EDG #550-D); `result == (count == 0)` is `r == (stack_count(s) == 0)`. (10) `stack_push` gains `stack_count(s) < INT_MAX` in its `requires`, since the `fold` of `nodes(n)` must prove its value clause (VeriFast's `count + 1` is a mathematical integer). (11) `stack_dispose`: `//@ invariant nodes(n, _);` is `CERASTES_INVARIANT(nodes(n))` (an instance in a loop invariant, item 10; the macro stands before the `while`, as in `tests/memory/pred_loop_dispose.c`) and the loop gains `CERASTES_DECREASES(nodes_count(n))` (every loop has a measure; a getter application over an instance of the invariant is a measure, item 12). (12) `stack_popn`: `//@ requires stack(stack, ?count) &*& 0 <= n &*& n <= count;` is `CERASTES_REQUIRES(stack(s) && 0 <= n && n <= stack_count(s))` and its `ensures` `stack(stack, count - n)` is `stack(s) && stack_count(s) == cerastes_old_value(stack_count(s)) - n`; the invariant `stack(stack, count - i) &*& i <= n` is `CERASTES_INVARIANT(stack(s) && i <= n && stack_count(s) == cerastes_old_value(stack_count(s)) - i)` (an instance, a getter application over it and the function's entry value in a loop invariant, items 9 and 10), (VeriFast's own conjuncts, in cerastes's spelling; the invariant is written before the `while`), and the loop gains `CERASTES_DECREASES(n - i)` (every loop has a measure); VeriFast's `main` does not call `stack_popn`, nor does this one (the call is exercised by `tests/memory/pred_loop_popn.c` and the twin `popn_n_above_count.c`).
// Left out: nothing of the program; `stack(stack, count)`'s `0 <= count` and `nodes`'s `0 < count` are the getters' `ensures` (`0 <= r` and the value clause), and the ghost `_` counts are not stated.
// Line map (this file : VeriFast's):  9 : 1   13 : 3   14 : 4   15 : 5   16 : 6   18 : 8   19 : 9   20 : 10   22 : 14   24 : 14   25 : 14   26 : 15   27 : 14   28 : 14   29 : 15   30 : 15   32 : 14   33 : 15   34 : 15   35 : 15   37 : 17   38 : 18   39 : 18   40 : 18   42 : 17   43 : 17   44 : 18   45 : 18   46 : 18   47 : 18   49 : 22   50 : 24   51 : 25   52 : 26   53 : 27   54 : 27   55 : 27   56 : 28   57 : 29   58 : 30   59 : 31   60 : 32   62 : 34   63 : 35   64 : 36   65 : 37   66 : 38   67 : 39   68 : 40   69 : 41   70 : 42   71 : 43   72 : 44   73 : 45   75 : 47   76 : 48   77 : 49   78 : 49   80 : 50   81 : 51   82 : 52   83 : 53   85 : 54   86 : 55   87 : 56   88 : 57   89 : 58   90 : 59   92 : 61   93 : 62   94 : 63   95 : 64   96 : 65   98 : 66   99 : 67   100 : 68   101 : 69   103 : 71   104 : 72   105 : 73   106 : 74   107 : 75   108 : 76   109 : 77   110 : 77   111 : 77   112 : 78   113 : 79   114 : 80   115 : 81   116 : 82   117 : 83   119 : 85   120 : 86   121 : 87   122 : 88   123 : 89   124 : 90   125 : 91   126 : 92   127 : 93   128 : 94   129 : 95   130 : 96   131 : 97   133 : 99   134 : 100   135 : 101   136 : 102   137 : 103   138 : 105   140 : 104   141 : 107   142 : 108   143 : 109   144 : 110   146 : 112   147 : 113   148 : 115   149 : 116   150 : 117   151 : 119   153 : 118   154 : 121   155 : 122   156 : 123   157 : 124   158 : 125   159 : 126   160 : 127   161 : 128   163 : 130   164 : 133   165 : 134   166 : 135   167 : 136   168 : 137   169 : 138   170 : 139   171 : 140   172 : 141   (lines of this file with no VeriFast line: 10 (`#include <limits.h>`), 11 (`#include <stdlib.h>`), 79 (`CERASTES_DECREASES(nodes_count(n))`), 84 (`struct node *next = n->next;`), 97 (`struct node *head = s->head;`), 139 (`CERASTES_DECREASES(n - i)`), 152 (`CERASTES_DECREASES(nodes_count(n))`))   (no counterpart: 2, 7, 11 to 13, 16, 19 to 21, 23, 33, 46, 60, 70, 84, 98, 106, 111, 114, 120, 129, 131, 132: blank lines, the `{` of a loop body (on its `while` line here), the `/*@ ... @*/` block replaced by the predicates and getters, and the `requires true;` / `ensures true;` clauses)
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

bool stack_is_empty(struct stack *s)
    CERASTES_REQUIRES(stack(s))
    CERASTES_ENSURES(r, stack(s) && stack_count(s) == cerastes_old_value(stack_count(s)) && r == (stack_count(s) == 0))
{
  CERASTES_UNFOLD(stack(s));
  struct node *head = s->head;
  CERASTES_UNFOLD(nodes(head));
  bool result = head == NULL;
  CERASTES_FOLD(nodes(head));
  CERASTES_FOLD(stack(s));
  return result;
}

long long nodes_get_sum(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, nodes(n) && nodes_count(n) == cerastes_old_value(nodes_count(n)) &&
                        (long long)INT_MIN * nodes_count(n) <= r && r <= (long long)INT_MAX * nodes_count(n))
    CERASTES_DECREASES(nodes_count(n))
{
  long long result = 0;
  CERASTES_UNFOLD(nodes(n));
  if (n != NULL) {
    struct node *next = n->next;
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
  struct node *head = s->head;
  long long result = nodes_get_sum(head);
  CERASTES_FOLD(stack(s));
  return result;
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

void stack_popn(struct stack *s, int n)
    CERASTES_REQUIRES(stack(s) && 0 <= n && n <= stack_count(s))
    CERASTES_ENSURES(stack(s) && stack_count(s) == cerastes_old_value(stack_count(s)) - n)
{
  int i = 0;
  CERASTES_INVARIANT(stack(s) && i <= n && stack_count(s) == cerastes_old_value(stack_count(s)) - i)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    stack_pop(s);
    i++;
  }
}

void stack_dispose(struct stack *s)
    CERASTES_REQUIRES(stack(s))
{
  CERASTES_UNFOLD(stack(s));
  struct node *n = s->head;
  CERASTES_INVARIANT(nodes(n))
  CERASTES_DECREASES(nodes_count(n))
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    struct node *next = n->next;
    free(n);
    n = next;
  }
  CERASTES_UNFOLD(nodes(n));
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
