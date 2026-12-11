// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pre-registered from record 0074 (Part P), before any run: verifies in both modes (VeriFast's tutorial_solutions/reverse.c whole, over `nodes(n)` and `stack(s)`, the getters `node_values(n)` and `stack_values(s)` of type `cerastes_seq(int)` and the `pure` function `seq_reverse`; S60 (a)'s `s60_a_reverse_*` and S60 (c)'s `s60_c_reverse.vpr` are its loop, and Part B's `tests/memory/pred_seq_stack_reverse.c`, `pred_seq_stack_pop.c` and `pred_seq_push.c` are `stack_reverse`, `stack_pop` and `stack_push` of it; twins: negative/reverse_*.c). UNSURE (not decided by the record, to settle at the first run): (a) `main`'s `CERASTES_CHECK(result1 == 20)` and `result2 == 10` after two pushes with no written step (S60 (b)'s fixture has the checks only after `stack_get_sum` and its two written `seq_sum` steps): whether Silicon gets `sq_at` of `sq_cat(sq_one(20), sq_cat(sq_one(10), sq_empty()))` at 0 and at 1 from the sequence axioms alone; (b) `stack_dispose`'s `CERASTES_CHECK(head == NULL)` after the `unfold` (S60 (b)'s fixture has no check: it verifies the leak rows on the branch where `head` is not null, and here the check is the explicit form): that `head == NULL` follows from `stack_values(s) == cerastes_seq_empty(int)` through the getter's `unfolding` on the unfolded `nodes(head)` (the check's row is a `check` error if it does not); the `if` after it is then dead; (c) the loop without the two lemmas (S60 (a) and (c) verified it as emitted VIR by hand, not this file's emission): the invariant's equation after one iteration needs `seq_reverse`'s definition unfolded once and Viper's append axioms; (d) `seq_reverse`'s implied element-range `requires` and `ensures` (item 4) at its recursive call and in `stack_reverse`'s invariant
// Port of VeriFast's tutorial_solutions/reverse.c (~/Documents/verifast at 0fb63506, 170 lines: `wc -l` says 169, the last line has no newline) to cerastes (record 0074, M4.5f3). VeriFast, from its source and its testsuite (not a run here): the tutorial's solution for a stack whose predicates carry the list of its values as an inductive `ints` and its own fixpoints (it uses none of `bin/list.gh`), with two lemmas by structural induction and one loop with two instances of `nodes`; `testsuite.mysh` line 452 verifies it with `verifast_both -c -disable_overflow_check` (the program has no arithmetic on `int` but the constants 10 and 20, so the option changes nothing here)
// Adaptation: (1) `#include "stdlib.h"` is `<cerastes.h>` and `<stdlib.h>` (vlibc's contracts); no `<limits.h>`, since this program states no length bound (see (2)). (2) The `/*@ ... @*/` block of lines 12 to 40: `inductive ints = ints_nil | ints_cons(int, ints)` (14) is the type `cerastes_seq(int)` with `ints_nil` as `cerastes_seq_empty(int)` and `ints_cons(v, t)` as `cerastes_seq_concat(cerastes_seq_of(int, v), t)`; `ints_head` and `ints_tail` (16 to 28) are `cerastes_seq_at(s, 0)` and `cerastes_seq_drop(s, 1)` where `stack_pop`'s contract uses them (their `switch` makes them total, `ints_head(ints_nil)` being 0; `_at` and `_drop` carry the rows `0 < len` and `1 <= len` of record 0074 item 5, which `stack_pop`'s `requires`, the image of VeriFast's `values != ints_nil`, discharges); `predicate nodes(struct node *node, ints values)` and `predicate stack(struct stack *stack, ints values)` (30 to 38) carry the value list as a predicate parameter, which cerastes's predicates cannot (question 548): they are the predicates `nodes(n)` and `stack(s)` and the getters `node_values(n)` and `stack_values(s)` (item 8), the getter's `cerastes_unfolding` holding VeriFast's `node == 0 ? values == ints_nil : ... values == ints_cons(value, values0)` (31 to 35) as a conditional over the predicate's own fields (so `values0` is `node_values(n->next)` and the `values` binder is the getter's value); the predicate's body is the null guard, `malloc_block_node(node)` as `cerastes_owns_block(n)` (which also carries the fields `node->next |-> ?next` and `node->value |-> ?value`, as in `verifast/sum.c`) and `nodes(next, ?values0)` as `nodes(n->next)`; unlike `sum_full.c`'s port the predicate holds no length clause, because this program never converts a length, so `stack_push` needs no bound (VeriFast's has none). (3) A parameter named like its predicate is renamed, since in C a parameter hides the predicate inside the contract (EDG error #109): `stack` is `s`, `node` is `n`, `create_stack`'s local `stack` is `s`. (4) The ghost `?values` of a `requires` whose scope reaches the `ensures` (55, 69, 123) is `cerastes_old_value(stack_values(s))` in the `ensures` and, for `stack_reverse`, in the loop invariant (item 8; S60 (e)); `stack(stack, ints_cons(value, values))` (56) is `stack(s) && stack_values(s) == cerastes_seq_concat(cerastes_seq_of(int, value), cerastes_old_value(stack_values(s)))`, `stack(stack, ints_tail(values)) &*& result == ints_head(values)` (70) is `stack(s) && stack_values(s) == cerastes_seq_drop(old, 1) && r == cerastes_seq_at(old, 0)`, and `result` is `r`; `values != ints_nil` (69) is `0 < cerastes_seq_len(stack_values(s))`, the form of S60 (b)'s fixture (Part B's `pred_seq_neq.c` takes `!= cerastes_seq_empty(int)`). (5) `ints_reverse` (113 to 118) is the `pure` function `seq_reverse`, total (a `?:` on the length 0 where VeriFast has the `switch`), its measure `cerastes_seq_len(s)`, its `cerastes_seq_drop(s, 1)` and `cerastes_seq_at(s, 0)` under the guard `len != 0`; `ints_append` (84 to 89) is `cerastes_seq_concat`, a prelude operation, so its fixpoint is not in this file. (6) `//@ open` and `//@ close` are `CERASTES_UNFOLD` and `CERASTES_FOLD`: `close nodes(0, ints_nil)` (49) and `close nodes(m, ints_nil)` (129) are `CERASTES_FOLD(nodes(NULL))` and `CERASTES_FOLD(nodes(m))` with `m` the null constant just assigned (the argument of a `fold` may be the null constant or a null local), `close nodes(m, ints_cons(value, values1))` (140) is `CERASTES_FOLD(nodes(m))` (the value follows from the getter, so no `values1`), `open nodes(n, _)` (143) is `CERASTES_UNFOLD(nodes(n))` over the pointer `n`, which is null there, and `open nodes(_, _)` (153) is `CERASTES_UNFOLD(nodes(head))` over a local `head` read from `s->head` (the wildcards need a pointer to name), followed by `CERASTES_CHECK(head == NULL);` and `if (head != NULL) { abort(); }`: VeriFast's `open nodes(_, _)` after `stack(stack, ints_nil)` leaves `head == 0` known (the body of `nodes(head, ints_nil)`), here the `check` states and proves it from `stack_values(s) == cerastes_seq_empty(int)` (as `verifast/stack.c`'s `stack_dispose` does for its count), and the `if` is the use of `head` that the natively compiled file needs (the C++20 front end warns #550 on a local that only a `(void)` cast or an annotation reads). (7) The loop: the invariant (132) `nodes(m, ?values1) &*& nodes(n, ?values2) &*& ints_reverse(values) == ints_append(ints_reverse(values2), values1)` is `nodes(n) && nodes(m) && seq_reverse(cerastes_old_value(stack_values(s))) == cerastes_seq_concat(seq_reverse(node_values(n)), node_values(m))`: the binders `?values1` and `?values2` are the getters applied to `m` and `n`, the ghost `values` is the entry value, and the two instances of one nullable predicate are record 0074 item 10's pair; the invariant and the measure stand before the `while` (cerastes's loop annotations precede the statement), and `CERASTES_DECREASES(cerastes_seq_len(node_values(n)))` is added because cerastes proves termination and VeriFast's loop has none (item 9). (8) `create_stack()` and `main()` are `(void)`, `malloc(...)` is converted by a C cast (C++ needs one), `stack == 0`, `n == 0` and `n != 0` are `== NULL` and `!= NULL`, `stack->head = 0` and `m = 0` are `NULL`, `if (...) { abort(); }` has its body on separate lines, and the `requires true;` and `ensures true;` clauses of `create_stack`, `stack_dispose` and `main` are absent. (9) `assert(result1 == 20)` and `assert(result2 == 10)` (165, 167) are `CERASTES_CHECK`; `CERASTES_CHECK` expands to nothing natively, so the two `(void)` lines keep the natively compiled file free of an unused-variable warning. (10) `stack_dispose`'s `requires stack(stack, ints_nil)` (149) is `stack(s) && stack_values(s) == cerastes_seq_empty(int)`
// Left out: nothing of the program's functions: `create_stack`, `stack_push`, `stack_pop`, `stack_reverse`, `stack_dispose` and `main` are all here. Of its ghost text: the inductive `ints` and the fixpoints `ints_head`, `ints_tail` and `ints_append` are the sequence type and operations (see (2) and (5)); `ints_append_nil_lemma` (91 to 100) and `ints_append_assoc_lemma` (102 to 111) and their two calls (130, 141) ARE left out: VeriFast proves `ints_append(v, ints_nil) == v` and the associativity of `ints_append` by induction over its own fixpoint; here neither is stated or proved, and the invariant's step is taken from Viper's sequence axioms, which are trusted (`cerastes_seq_concat` is a prelude operation, record 0074; S60 (a), S60 (c)), together with `seq_reverse`'s definition; and the ghost `assert nodes(next, ?values2tail) &*& n->value |-> ?value;` (136) only binds names that no clause here uses (lemmas as ghost code are Part L, session 4, and would be the home of a port that wrote them)
// Line map (this file : VeriFast's):  9 : 1   10 : 1   12 : 3   13 : 4   14 : 5   15 : 6   17 : 8   18 : 9   19 : 10   21 : 30   23 : 30   24 : 30   25 : 30   26 : 30   27 : 32   28 : 35   30 : 30   31 : 30   32 : 31   33 : 35   35 : 37   36 : 37   37 : 38   38 : 38   40 : 37   41 : 37   42 : 37   43 : 38   44 : 38   46 : 42   47 : 44   48 : 45   49 : 46   50 : 47   51 : 47   52 : 47   53 : 48   54 : 49   55 : 50   56 : 51   57 : 52   59 : 54   60 : 55   61 : 56   62 : 57   63 : 58   64 : 59   65 : 60   66 : 60   67 : 60   68 : 61   69 : 62   70 : 63   71 : 64   72 : 65   73 : 66   75 : 68   76 : 69   77 : 70   78 : 71   79 : 72   80 : 73   81 : 74   82 : 75   83 : 76   84 : 77   85 : 78   86 : 79   87 : 80   89 : 113   91 : 113   92 : 116   93 : 118   95 : 122   96 : 123   97 : 124   98 : 125   99 : 126   100 : 127   101 : 128   102 : 129   103 : 132   105 : 131   106 : 134   107 : 135   108 : 137   109 : 138   110 : 139   111 : 140   112 : 142   113 : 143   114 : 144   115 : 145   116 : 146   118 : 148   119 : 149   120 : 151   121 : 152   123 : 153   128 : 154   129 : 155   131 : 157   132 : 160   133 : 161   134 : 162   135 : 163   136 : 164   137 : 165   138 : 166   139 : 167   142 : 168   143 : 169   144 : 170   (lines of this file with no VeriFast line: 90 (`CERASTES_DECREASES(cerastes_seq_len(s))`), 104 (`CERASTES_DECREASES(cerastes_seq_len(node_values(n)))`), 122 (`struct node *head = s->head;`), 124 (`CERASTES_CHECK(head == NULL);`), 125 (`if (head != NULL) {`), 126 (`abort();`), 127 (`}`), 140 (`(void)result1;`), 141 (`(void)result2;`))   (VeriFast lines with no counterpart: 2, 7 and 36, 39, 41, 53, 67, 119, 121, 147, 156 (blank lines), 11 to 29 (`/*@`, the type `ints`, `ints_head` and `ints_tail`: the sequence type and operations), 33 and 34 (the lines of `nodes`'s body inside the conditional, whose content is the getter and the predicate), 40 (`@*/`), 43 and 150 (`//@ requires true;`, `//@ ensures true;`), 81 to 112 (`/*@`, `ints_append` as `cerastes_seq_concat`, the two lemmas), 114, 115 and 117 (the `switch` lines of `ints_reverse`), 120 (`@*/`), 130 and 141 (the two lemma calls), 133 (the `{` of the loop body, on its `while` line here), 136 (the ghost `assert`), 158 and 159 (`requires true;` and `ensures true;` of `main`))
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

void stack_push(struct stack *s, int value)
    CERASTES_REQUIRES(stack(s))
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

CERASTES_PURE cerastes_seq(int) seq_reverse(cerastes_seq(int) s)
    CERASTES_DECREASES(cerastes_seq_len(s))
{
  return cerastes_seq_len(s) == 0 ? s : cerastes_seq_concat(seq_reverse(cerastes_seq_drop(s, 1)), cerastes_seq_of(int, cerastes_seq_at(s, 0)));
}

void stack_reverse(struct stack *s)
    CERASTES_REQUIRES(stack(s))
    CERASTES_ENSURES(stack(s) && stack_values(s) == seq_reverse(cerastes_old_value(stack_values(s))))
{
  CERASTES_UNFOLD(stack(s));
  struct node *n = s->head;
  struct node *m = NULL;
  CERASTES_FOLD(nodes(m));
  CERASTES_INVARIANT(nodes(n) && nodes(m) && seq_reverse(cerastes_old_value(stack_values(s))) == cerastes_seq_concat(seq_reverse(node_values(n)), node_values(m)))
  CERASTES_DECREASES(cerastes_seq_len(node_values(n)))
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    struct node *next = n->next;
    n->next = m;
    m = n;
    n = next;
    CERASTES_FOLD(nodes(m));
  }
  CERASTES_UNFOLD(nodes(n));
  s->head = m;
  CERASTES_FOLD(stack(s));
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
  int result1 = stack_pop(s);
  CERASTES_CHECK(result1 == 20);
  int result2 = stack_pop(s);
  CERASTES_CHECK(result2 == 10);
  (void)result1;
  (void)result2;
  stack_dispose(s);
  return 0;
}
