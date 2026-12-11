// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pre-registered from record 0074 (Part P), before any run: verifies in both modes (VeriFast's tutorial_solutions/sum_full.c whole, over `nodes(n)` and `stack(s)`, the getters `node_values(n)` and `stack_values(s)` of type `cerastes_seq(int)` and the total `pure` function `seq_sum`; its emitted form is S60 (b)'s `tests/viper-smoke/memory/s60_b_sum_full.vpr`, Part B's `tests/memory/pred_seq_nodes_get_sum.c`, `pred_seq_stack_pop.c` and `pred_seq_push.c` are `nodes_get_sum`, `stack_pop`, `stack_push` and `stack_dispose` of it; twins: negative/sum_full_*.c). UNSURE (not decided by the record, to settle at the first run): (a) `main`'s two written steps spelled `cerastes_seq_concat(cerastes_seq_of(int, 10), cerastes_seq_empty(int))` and the same with `20` in front, which are the terms of the fixture's `assert`s (`_of(int, 20, 10)` would give `sq_cat(sq_one(20), sq_one(10))`, a different term from the one `stack_push`'s contract builds, so it is not used); (b) `nodes_get_sum` written as VeriFast has it but for the call's argument, which goes through the local `next` (see Adaptation (10)), `long long tailSum = nodes_get_sum(next); result = n->value + tailSum;` (Part B's file has `result = nodes_get_sum(next); result += n->value;`): the `int` plus `long long` bound through `seq_sum`'s guarded `ensures` at the call (fact (i)); (c) `stack_get_sum`'s `ensures` `r == seq_sum(stack_values(s))` over the folded `stack(s)` after the call's `node_values(head) == cerastes_old_value(node_values(head))`; (d) `stack_dispose`'s `CERASTES_CHECK(head == NULL)` after the `unfold` (the fixture has none): that `head == NULL` follows from `stack_values(s) == cerastes_seq_empty(int)` on the unfolded `nodes(head)`, the `if` after it then dead; (e) `seq_sum`'s definition check proves item 6's rows (the length fits, guarded by `INT_MAX < len`) and item 4's `ensures`; (f) `stack_get_sum`'s `r` and `main`'s `sum` are `long long` and `main`'s `check(sum == 30)` is on a `long long`
// Port of VeriFast's tutorial_solutions/sum_full.c (~/Documents/verifast at 0fb63506, 141 lines: `wc -l` says 140, the last line has no newline) to cerastes (record 0074, M4.5f3). VeriFast, from its source and its testsuite (not a run here): the tutorial's solution; `testsuite.mysh` line 449 verifies it with `verifast_both -c -disable_overflow_check` (its `int` sums overflow otherwise; the fixpoint `ints_sum` is a mathematical integer); the predicates carry the value list as an inductive `ints` with its own fixpoints (no `bin/list.gh`, which has no sum), and `main` checks the sum and two pops by `assert`; it is the content-aware sibling of `verifast/sum.c`, which keeps a count
// Adaptation: (1) `#include "stdlib.h"` is `<cerastes.h>`, `<limits.h>` and `<stdlib.h>` (vlibc's contracts). (2) The `/*@ ... @*/` block of lines 12 to 40 is as in `verifast/reverse.c` (its Adaptation (2)): `ints` is `cerastes_seq(int)`, `ints_nil` is `cerastes_seq_empty(int)`, `ints_cons(v, t)` is `cerastes_seq_concat(cerastes_seq_of(int, v), t)`, `ints_head(values)` and `ints_tail(values)` (16 to 28) are `cerastes_seq_at(.., 0)` and `cerastes_seq_drop(.., 1)` in `stack_pop`'s contract, and `nodes(struct node *node, ints values)` and `stack(struct stack *stack, ints values)` (30 to 38) are the predicates `nodes(n)` and `stack(s)` with the getters `node_values(n)` and `stack_values(s)` (question 548, item 8); here `nodes` also holds the value clause `cerastes_seq_len(node_values(n->next)) < INT_MAX` (item 3: a length against an integer constant), which VeriFast's predicate does not have: it keeps every list to at most `INT_MAX` elements (the clause bounds the tail of each node) so that `seq_sum`'s `long long` bounds and `nodes_get_sum`'s `result` arithmetic cannot overflow (the same device as `verifast/sum.c`'s `nodes_count(n->next) < INT_MAX`, question 550), and `stack_push` states `cerastes_seq_len(stack_values(s)) < INT_MAX` in its `requires` so that its `fold` of `nodes(n)` proves the clause (VeriFast's `stack_push` has no `requires` beyond `stack`; its lists are unbounded). This is a choice, not a necessity: the bound could stand on the two sum functions instead (`nodes` without the clause, as VeriFast's body has it, `stack_push` with `requires stack(s)` only, and `cerastes_seq_len(..) <= INT_MAX` in the `requires` of `nodes_get_sum` and `stack_get_sum`; Audit P's variant, build/m4.5f3/s2/audit-p/sum_full_alt.c, verifies in C23 and is not kept in tests); the port keeps the bound in the predicate and on `stack_push` as the plan's S60 (b) chose and as question 550 did for `sum.c`, so it proves `stack_push` for fewer stacks than VeriFast's does. (3) A parameter named like its predicate is renamed, since in C a parameter hides the predicate inside the contract (EDG error #109): `stack` is `s`, `node` is `n`, `create_stack`'s local `stack` is `s`. (4) `fixpoint int ints_sum(ints values)` (56 to 61) is the `pure` function `seq_sum` of a `cerastes_seq(int)`, returning `long long` and total with no `requires`: its body is `(len == 0 || INT_MAX < len) ? 0 : at(s, 0) + seq_sum(drop(s, 1))` and its `ensures` is `INT_MAX < len || (INT_MIN * len <= r && r <= INT_MAX * len)` (the lengths cast to `long long`), its measure `cerastes_seq_len(s)`: S60 (b) found that the `ensures` needs the guard `INT_MAX < len ||` (item 6's row "the length fits `size_t`" is not provable without it: the twin `negative/pred_seq_seq_sum_no_guard.c`), and that the body needs its own guard to stay in `long long`; the guard is never taken for a list the program holds (every list has at most `INT_MAX` elements), it only makes the function total. (5) `int nodes_get_sum`, `int stack_get_sum`, their `int result` and `int tailSum` and `main`'s `int sum` are `long long`, because cerastes checks the `int` sum for overflow and the sum of `int` values may overflow an `int` (VeriFast's `-disable_overflow_check`); `result == ints_sum(values)` (67, 81) is `r == seq_sum(node_values(n))` and `r == seq_sum(stack_values(s))`, and `nodes(node, values)` after the call (67, 81) is `nodes(n) && node_values(n) == cerastes_old_value(node_values(n))` (`stack(s)` likewise): the `?values` binder of the `requires` is the entry value (item 8); `stack_push`'s and `stack_pop`'s contracts (89 to 115) are those of `verifast/reverse.c` (its Adaptation (4)), `values != ints_nil` (104) being `0 < cerastes_seq_len(stack_values(s))` (S60 (b)'s form). (6) `//@ open` and `//@ close` are `CERASTES_UNFOLD` and `CERASTES_FOLD`: `close nodes(0, ints_nil)` (49) is `CERASTES_FOLD(nodes(NULL))`, and `open nodes(_, _)` (122) is `CERASTES_UNFOLD(nodes(head))` over a local `head` read from `s->head` (the wildcard needs a pointer to name), followed by `CERASTES_CHECK(head == NULL);` and `if (head != NULL) { abort(); }`: VeriFast's `open nodes(_, _)` after `stack(stack, ints_nil)` leaves `head == 0` known, here the `check` states and proves it from `stack_values(s) == cerastes_seq_empty(int)` (as `verifast/stack.c`'s `stack_dispose` does for its count), and the `if` is the use of `head` that the natively compiled file needs (the C++20 front end warns #550 on a local that only a `(void)` cast or an annotation reads); `stack_dispose`'s `requires stack(stack, ints_nil)` (118) is `stack(s) && stack_values(s) == cerastes_seq_empty(int)`. (7) `nodes_get_sum` gains `CERASTES_DECREASES(cerastes_seq_len(node_values(n)))` (item 9: a length measure over the getter of the held instance), because cerastes proves termination and VeriFast's recursion has none. (8) `create_stack()` and `main()` are `(void)`, `malloc(...)` is converted by a C cast (C++ needs one), `stack == 0`, `node != 0` and `n == 0` are `== NULL` and `!= NULL`, `stack->head = 0` is `NULL`, `if (...) { abort(); }` has its body on separate lines, and the `requires true;` and `ensures true;` clauses of `create_stack`, `stack_dispose` and `main` are absent. (9) `main` (126 to 141): `assert(sum == 30)`, `assert(result1 == 20)` and `assert(result2 == 10)` (134, 136, 138) are `CERASTES_CHECK`, and the two `CERASTES_CHECK(seq_sum(...) == ...)` lines before the first are written steps that VeriFast does not need (it evaluates `ints_sum(ints_cons(20, ints_cons(10, ints_nil)))` by the fixpoint's definition on a constructor term; Silicon unfolds the function `seq_sum` only at the terms it is applied to, and S60 (b) found that `sum == 30` fails without them: `negative/sum_full_main_no_steps.c`): `seq_sum([10]) == 10` then `seq_sum([20, 10]) == 30`, spelled as the terms `stack_push`'s contract builds (`_concat(_of(v), old)` over `_empty`), each with item 4's element-range row of its argument; `CERASTES_CHECK` expands to nothing natively, so the three `(void)` lines keep the natively compiled file free of an unused-variable warning. (10) VeriFast's `nodes_get_sum(node->next)` (72) and `nodes_get_sum(stack->head)` (84) become `struct node *next = n->next;` (L75) and `struct node *head = s->head;` (L88) followed by the call on the variable: an argument that is not a variable is refused, as in `verifast/sum.c`'s Adaptation (8)
// Left out: nothing of the program: `create_stack`, `nodes_get_sum`, `stack_get_sum`, `stack_push`, `stack_pop`, `stack_dispose` and `main` are all here. Of its ghost text: the inductive `ints` and the fixpoints `ints_head` and `ints_tail` are the sequence type and operations (see (2)), `ints_sum` is `seq_sum`; the file has no lemma (VeriFast's `sum_full.c` has none), so nothing is "not needed" for a lemma; the ghost `values` binders (66, 80, 90, 104) are entry values or the getters
// Line map (this file : VeriFast's):  9 : 1   11 : 1   13 : 3   14 : 4   15 : 5   16 : 6   18 : 8   19 : 9   20 : 10   22 : 30   24 : 30   25 : 30   26 : 30   27 : 30   28 : 32   29 : 35   31 : 30   32 : 30   33 : 31   34 : 35   36 : 37   37 : 37   38 : 38   39 : 38   41 : 37   42 : 37   43 : 37   44 : 38   45 : 38   47 : 42   48 : 44   49 : 45   50 : 46   51 : 47   52 : 47   53 : 47   54 : 48   55 : 49   56 : 50   57 : 51   58 : 52   60 : 56   63 : 56   64 : 59   65 : 61   67 : 65   68 : 66   69 : 67   71 : 68   72 : 69   73 : 70   74 : 71   76 : 72   77 : 73   78 : 74   79 : 75   80 : 76   81 : 77   83 : 79   84 : 80   85 : 81   86 : 82   87 : 83   89 : 84   90 : 85   91 : 86   92 : 87   94 : 89   95 : 90   96 : 91   97 : 92   98 : 93   99 : 94   100 : 95   101 : 95   102 : 95   103 : 96   104 : 97   105 : 98   106 : 99   107 : 100   108 : 101   110 : 103   111 : 104   112 : 105   113 : 106   114 : 107   115 : 108   116 : 109   117 : 110   118 : 111   119 : 112   120 : 113   121 : 114   122 : 115   124 : 117   125 : 118   126 : 120   127 : 121   129 : 122   134 : 123   135 : 124   137 : 126   138 : 129   139 : 130   140 : 131   141 : 132   142 : 133   145 : 134   146 : 135   147 : 136   148 : 137   149 : 138   153 : 139   154 : 140   155 : 141   (lines of this file with no VeriFast line: 10 (`#include <limits.h>`), 61 (`CERASTES_ENSURES(r, INT_MAX < cerastes_seq_len(s) || ...)`), 62 (`CERASTES_DECREASES(cerastes_seq_len(s))`), 70 (`CERASTES_DECREASES(cerastes_seq_len(node_values(n)))`), 75 (`struct node *next = n->next;`), 88 (`struct node *head = s->head;`), 128 (`struct node *head = s->head;`), 130 (`CERASTES_CHECK(head == NULL);`), 131 (`if (head != NULL) {`), 132 (`abort();`), 133 (`}`), 143 (`CERASTES_CHECK(seq_sum(cerastes_seq_...`), 144 (`CERASTES_CHECK(seq_sum(cerastes_seq_...`), 150 (`(void)sum;`), 151 (`(void)result1;`), 152 (`(void)result2;`))   (VeriFast lines with no counterpart: 2, 7, 11 to 29 (`/*@`, the type `ints`, `ints_head` and `ints_tail`: the sequence type and operations), 33 and 34 (the lines of `nodes`'s body inside the conditional, whose content is the getter and the predicate), 36, 39, 41, 53, 64, 78, 88, 102, 125 (blank lines), 40 and 63 (`@*/`), 43, 119, 127 and 128 (`//@ requires true;`, `//@ ensures true;`), 54, 55, 57, 58, 60, 62 (`/*@`, the `switch` lines and the blank lines of `ints_sum`), 116 (a blank line))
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

CERASTES_PURE cerastes_seq(int) node_values(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_DECREASES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? cerastes_seq_empty(int) : cerastes_seq_concat(cerastes_seq_of(int, n->value), node_values(n->next)));
}

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && cerastes_seq_len(node_values(n->next)) < INT_MAX);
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

struct stack *create_stack(void)
    CERASTES_ENSURES(r, stack(r) && stack_values(r) == cerastes_seq_empty(int))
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

CERASTES_PURE long long seq_sum(cerastes_seq(int) s)
    CERASTES_ENSURES(r, INT_MAX < cerastes_seq_len(s) || ((long long)INT_MIN * (long long)cerastes_seq_len(s) <= r && r <= (long long)INT_MAX * (long long)cerastes_seq_len(s)))
    CERASTES_DECREASES(cerastes_seq_len(s))
{
  return (cerastes_seq_len(s) == 0 || INT_MAX < cerastes_seq_len(s)) ? 0 : cerastes_seq_at(s, 0) + seq_sum(cerastes_seq_drop(s, 1));
}

long long nodes_get_sum(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, nodes(n) && node_values(n) == cerastes_old_value(node_values(n)) && r == seq_sum(node_values(n)))
    CERASTES_DECREASES(cerastes_seq_len(node_values(n)))
{
  CERASTES_UNFOLD(nodes(n));
  long long result = 0;
  if (n != NULL) {
    struct node *next = n->next;
    long long tailSum = nodes_get_sum(next);
    result = n->value + tailSum;
  }
  CERASTES_FOLD(nodes(n));
  return result;
}

long long stack_get_sum(struct stack *s)
    CERASTES_REQUIRES(stack(s))
    CERASTES_ENSURES(r, stack(s) && stack_values(s) == cerastes_old_value(stack_values(s)) && r == seq_sum(stack_values(s)))
{
  CERASTES_UNFOLD(stack(s));
  struct node *head = s->head;
  long long result = nodes_get_sum(head);
  CERASTES_FOLD(stack(s));
  return result;
}

void stack_push(struct stack *s, int value)
    CERASTES_REQUIRES(stack(s) && cerastes_seq_len(stack_values(s)) < INT_MAX)
    CERASTES_ENSURES(stack(s) && stack_values(s) == cerastes_seq_concat(cerastes_seq_of(int, value), cerastes_old_value(stack_values(s))))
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
    CERASTES_ENSURES(r, stack(s) && stack_values(s) == cerastes_seq_drop(cerastes_old_value(stack_values(s)), 1) && r == cerastes_seq_at(cerastes_old_value(stack_values(s)), 0))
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
    CERASTES_REQUIRES(stack(s) && stack_values(s) == cerastes_seq_empty(int))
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
  long long sum = stack_get_sum(s);
  CERASTES_CHECK(seq_sum(cerastes_seq_concat(cerastes_seq_of(int, 10), cerastes_seq_empty(int))) == 10);
  CERASTES_CHECK(seq_sum(cerastes_seq_concat(cerastes_seq_of(int, 20), cerastes_seq_concat(cerastes_seq_of(int, 10), cerastes_seq_empty(int)))) == 30);
  CERASTES_CHECK(sum == 30);
  int result1 = stack_pop(s);
  CERASTES_CHECK(result1 == 20);
  int result2 = stack_pop(s);
  CERASTES_CHECK(result2 == 10);
  (void)sum;
  (void)result1;
  (void)result2;
  stack_dispose(s);
  return 0;
}
