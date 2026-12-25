// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pre-registered from record 0077 items 1 to 8 and 11 and the plan's section 3, Part P, before any run on a build with Part F: verifies in both modes (the seven functions of VeriFast's tutorial_solutions/push_all.c, `nodes(n)`, `stack(s)` and the getters `nodes_count` and `stack_count`; the two loops keep their list by `CERASTES_KEEPS`)
// Port of VeriFast's tutorial_solutions/push_all.c (~/Documents/verifast at 0fb63506, sha256 e0f9d13232195b66...) to cerastes (record 0077, S14). VeriFast, run on a copy of the original on 2026-12-25 (`~/Documents/verifast/bin/verifast`, dated 2026-10-07, its commit not determined): `verifast -c -disable_overflow_check push_all.c`, the flags of VeriFast's `testsuite.mysh` (line 451), reports `0 errors found (87 statements verified)`; without the flag it reports `push_all.c(98,10-12): error: Potential arithmetic overflow. (Cannot prove (i + 1) <= INT_MAX.)` in `stack_get_count`, so VeriFast proves no bound of the count, and cerastes does (the value clause below)
// Adaptation: `#include "stdlib.h"` is `<cerastes.h>`, `<limits.h>` and `<stdlib.h>` (vlibc's contracts); `predicate nodes(struct node *node, int count)` and `predicate stack(struct stack *stack, int count)` carry the count as a parameter, which cerastes's predicates cannot (question 548): the predicates `nodes(n)` and `stack(s)` and the getters `nodes_count(n)` and `stack_count(s)`, as in the port of stack.c (tests/memory/verifast/stack.c, whose header says why the only value clause is `nodes_count(n->next) < INT_MAX`); `lseg`, `nodes_to_lseg_lemma`, `lseg_to_nodes_lemma`, `lseg_add_lemma` and `lseg_append_lemma` have no counterpart: the walk keeps the list it has passed (record 0077), and each loop says what the kept part carries with `CERASTES_KEEPS(nodes_count(n) <= INT_MAX - i, cerastes_whole(nodes_count(n)) == i + nodes_count(n))` (`k` for `i` in `stack_push_all`): under the condition that the count of the rest fits beside the count passed, the whole list's count is their sum; the invariant `lseg(head, n, i) &*& lseg(n, 0, count - i)` is `nodes(n)`, the bounds of `i` and `i + nodes_count(n) == cerastes_old_value(stack_count(s))`, and cerastes also wants the measure `nodes_count(n)` (it checks termination); `while (n->next != 0)` of `stack_push_all` is a `for (;;)` that leaves by `break` once the node is opened and its `next` is null, because a node dereference in the condition of a walk over a user's predicate is not built (record 0077, Not built); the `else` branch with `CERASTES_UNFOLD(nodes(n))` closes the empty instance that `other` held (VeriFast's `lseg_to_nodes_lemma(stack->head)` after the `if`); `(void)k;` reads the counter of the walk in native code (only annotations read it); `stack_push_all` requires `stack_count(s) + stack_count(other) <= INT_MAX` (in `long long`, and its `ensures` likewise), and `stack_push` requires `stack_count(s) < INT_MAX`, because the getter is a C `int` (VeriFast's count is a mathematical integer); the parameters `stack` and `node` and `create_stack`'s local `stack` are `s` and `n`; `//@ open` and `//@ close` are `CERASTES_UNFOLD` and `CERASTES_FOLD`; `struct stack *create_stack()` and `int main()` are `(void)`, `malloc(...)` is converted by a C cast, `== 0` is `== NULL`; `stack_dispose`'s `requires stack(stack, 0)` is `stack(s) && stack_count(s) == 0` and its `open nodes(_, _)` is `CERASTES_UNFOLD(nodes(head))` over a local `head = s->head` that is really read; after the `unfold` stand `CERASTES_CHECK(head == NULL);` and then the real statement `if (head != NULL) { abort(); }` (lines 153 to 155), which the original has not (as in stack.c's port, whose header says why: after the `unfold` the leak check sees a null `head`); the check proves the `if` dead; the `requires true;` of `create_stack` and `main` and the `ensures true;` of `stack_dispose` and `main` are absent
// Left out: no function; `lseg` and its four lemmas (lines 36 to 79 and 109 to 120 of the original) are ghost and replaced by the clause.
// Line map (this file : VeriFast's):  9 : 1   13 : 3   14 : 4   15 : 5   16 : 6   18 : 8   19 : 9   20 : 10   32 : 14   34 : 15   37 : 17   39 : 18   49 : 22   50 : 24   52 : 26   53 : 27   54 : 27   56 : 28   57 : 29   58 : 30   59 : 31   60 : 32   62 : 83   63 : 84   64 : 85   65 : 86   66 : 87   67 : 88   68 : 90   69 : 91   70 : 94   73 : 93   74 : 96   75 : 97   76 : 98   77 : 100   78 : 103   79 : 104   80 : 105   82 : 124   83 : 125   84 : 126   85 : 127   86 : 128   87 : 130   88 : 132   89 : 133   90 : 134   91 : 136   93 : 141   96 : 138   97 : 147   99 : 138   103 : 145   105 : 148   107 : 150   109 : 153   112 : 154   113 : 156   114 : 157   116 : 159   117 : 160   118 : 161   119 : 162   120 : 163   121 : 164   122 : 165   123 : 165   125 : 166   126 : 167   127 : 168   128 : 169   129 : 170   130 : 171   132 : 173   133 : 174   134 : 175   135 : 176   136 : 177   137 : 178   138 : 179   139 : 180   140 : 181   141 : 182   142 : 183   143 : 184   144 : 185   146 : 187   147 : 188   148 : 190   149 : 191   151 : 192   156 : 193   157 : 194   159 : 196   160 : 199   161 : 200   162 : 201   163 : 202   164 : 203   165 : 204   166 : 205   167 : 206   168 : 207   (no counterpart: 10 to 12, 17, 21 to 31, 33, 35 to 36, 38, 40 to 48, 51, 55, 61, 71 to 72, 81, 92, 94 to 95, 98, 100 to 102, 104, 106, 108, 110 to 111, 115, 124, 131, 145, 150, 152 to 155, 158: blank lines, predicates and getters in place of the `/*@ ... @*/` blocks, the measure and `CERASTES_KEEPS` lines of the two loops (71, 72, 94, 95), the counter `k` (92, 104, 106), the local `next` with the `break` that stands for the loop's condition (98, 100 to 102), the `CERASTES_FOLD` that closes the joined node (108, where the original calls its lemmas), the `else` branch (110, 111), the local `head` of `stack_dispose`, its `CERASTES_CHECK` and its `if` with `abort()` (150, 152 to 155), `requires true;` / `ensures true;`)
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

int stack_get_count(struct stack *s)
    CERASTES_REQUIRES(stack(s))
    CERASTES_ENSURES(r, stack(s) && stack_count(s) == cerastes_old_value(stack_count(s)) && r == stack_count(s))
{
  CERASTES_UNFOLD(stack(s));
  struct node *head = s->head;
  struct node *n = head;
  int i = 0;
  CERASTES_INVARIANT(nodes(n) && 0 <= i && i <= INT_MAX - nodes_count(n) && i + nodes_count(n) == cerastes_old_value(stack_count(s)))
  CERASTES_DECREASES(nodes_count(n))
  CERASTES_KEEPS(nodes_count(n) <= INT_MAX - i, cerastes_whole(nodes_count(n)) == i + nodes_count(n))
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    n = n->next;
    i++;
  }
  CERASTES_FOLD(stack(s));
  return i;
}

void stack_push_all(struct stack *s, struct stack *other)
    CERASTES_REQUIRES(stack(s) && stack(other) && (long long)stack_count(s) + (long long)stack_count(other) <= INT_MAX)
    CERASTES_ENSURES(stack(s) && (long long)stack_count(s) == (long long)cerastes_old_value(stack_count(other)) + (long long)cerastes_old_value(stack_count(s)))
{
  CERASTES_UNFOLD(stack(s));
  CERASTES_UNFOLD(stack(other));
  struct node *head0 = other->head;
  free(other);
  struct node *n = head0;
  if (n != NULL) {
    int k = 0;
    CERASTES_INVARIANT(nodes(n) && n != NULL && 0 <= k && k <= INT_MAX - nodes_count(n) && k + nodes_count(n) == cerastes_old_value(stack_count(other)))
    CERASTES_DECREASES(nodes_count(n))
    CERASTES_KEEPS(nodes_count(n) <= INT_MAX - k, cerastes_whole(nodes_count(n)) == k + nodes_count(n))
    for (;;) {
      CERASTES_UNFOLD(nodes(n));
      struct node *next = n->next;
      if (next == NULL) {
        CERASTES_UNFOLD(nodes(next));
        break;
      }
      n = next;
      k++;
    }
    (void)k;
    n->next = s->head;
    CERASTES_FOLD(nodes(n));
    s->head = head0;
  } else {
    CERASTES_UNFOLD(nodes(n));
  }
  CERASTES_FOLD(stack(s));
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
