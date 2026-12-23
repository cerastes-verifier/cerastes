// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: the port of VeriFast's `examples/functions/functions.c` without its predicate families (question 709): a map over a list by a call through a pointer of the plain type `fmap`, a recursion that reads a value by its index, a disposing loop; `map` and `maprec` keep the length, which `main`'s two `list_ith` calls need. Twins: negative/functions_*.c; the two value checks of `main` are tests/memory/fnptr_map_plus_one.c
// Port of VeriFast's examples/functions/functions.c (VeriFast 0fb63506; 202 lines: `wc -l` says 201, the last line has no newline). VeriFast, run here with that checkout's `bin/verifast`: it rejects the file as it stands (`functions.c(17,1-10): error: Duplicate datatype name`: its `inductive list` has the name of one in the prelude's `bin/list.gh`) and no line of `testsuite.mysh` names it (its one commit, 60071704 of 2009, calls it an attempt); with the ghost names `list`, `nil`, `cons`, `length` and `foreach` renamed it verifies under `-c -disable_overflow_check` (69 statements) and fails without the option at line 141 (`Potential arithmetic overflow`)
// Adaptation: (1) `#include "stdlib.h"` is `<cerastes.h>`, `<limits.h>` and `<stdlib.h>`. (2) `inductive list` is `cerastes_seq(int)`; `lseg(n, 0, v)` (every use has `to == 0`) is the predicate `nodes(n)` with the getter `node_values(n)`, `list(l, v)` is `list(l)` with `list_values(l)` (cerastes's predicates carry no value parameter: question 548); `ith` is `cerastes_seq_at` and `length` is `cerastes_seq_len` (`ith` is total, 0 on `nil`, and `cerastes_seq_at` is not: it stands only under `0 <= i && i < cerastes_seq_len(...)`, so nothing is lost). (3) A `?v` of a `requires` that the `ensures` names is `cerastes_old_value(...)`, and `ensures list(l, v)` states the same sequence as at entry. (4) `map`'s `void *f` is `fmap *f` (a `void *` cannot be passed on as `fmap *`: the front end refuses it, EDG #167, both modes); `is_fmap(f) == true` is `f != NULL` (record 0076 item 3); `fmap` is a plain function type with the empty contract (`ensures fmap_post(this)(x, result)` is a predicate family, which cerastes has not: question 709); so `ensures lseg(n, 0, ?w) &*& foreach(v, w, fmap_post_ctor(f))` keeps only that `w` is as long as `v` (`map` likewise). (5) `plusOne`'s `x + 1` overflows for `INT_MAX`, and the type `fmap` has no `requires` it could lean on: the function `abort`s on `INT_MAX` first, so every input on which the original is defined gives the same result (the original states no bound; with VeriFast's overflow check on, `x + 1` fails at line 141). `plusOne`'s own postcondition `fmap_post(plusOne)(x, result)`, whose instance is `out == x + 1` (lines 126, 127, 139), is its `ensures(r, x < INT_MAX && r == x + 1)`, though the plain type `fmap` asks nothing of it. (6) `open` and `close` are `CERASTES_UNFOLD` and `CERASTES_FOLD`; `close lseg(0, 0, nil)` is `CERASTES_FOLD(nodes(NULL))` and `open lseg(0, 0, _)` after the loop is `CERASTES_UNFOLD(nodes(current))`, `current` being null there. (7) `nodes_ith` and `maprec` are used before their definitions: each has a prototype that carries its contract. (8) An argument of a function whose contract holds an instance is a constant or an unmarked local (record 0069 item 4), so `nodes_ith(n->next, i - 1)` takes the locals `next` and `j`, `maprec(l->head, f)` takes `head` and `maprec(n->next, f)` takes `next`. (9) `CERASTES_DECREASES` on `nodes_ith`, `maprec` and the loop (before the `while`): cerastes proves termination. (10) `main`'s `tmp` and `tmp2` have no check to read them, so each has a `(void)` line for the natively compiled file; the casts of `malloc`, the `== NULL` and `!= NULL` tests, `(void)` parameter lists and the absent `requires true;` and `ensures true;` are as in the other ports
// Left out: the two asserts `tmp == 11` and `tmp2 == 6` (lines 195, 197: nothing says what `f` does; a contract type says it in tests/memory/fnptr_map_plus_one.c); the predicate families `fmap_pre` and `fmap_post`, the instance for `plusOne` as an instance (its fact is `plusOne`'s postcondition), the constructor `fmap_post_ctor` and the predicate `foreach` with their ghost statements (lines 19 to 27, 122 to 130, 135, 142, 148, 159, 164, 173, 174, 186 to 192; question 709, M8: record 0076 'Not built'); the `assert`s of lines 153 and 171 (they bind names that only the families use); `int oldVal = n->value;` (166), which only the ghost `close fmap_post_ctor(f)(oldVal, newVal)` reads (kept with `(void)oldVal;` the C++20 run warns #550, set but never used, and a verified test has no warning)
// Line map (this file : VeriFast's):  9 : 5   11 : 5   13 : 7   14 : 8   15 : 9   16 : 10   18 : 12   19 : 13   20 : 14   22 : 29   24 : 29   25 : 29   26 : 29   27 : 29   28 : 30   29 : 29   31 : 29   32 : 29   33 : 30   34 : 29   36 : 32   37 : 32   38 : 33   39 : 32   41 : 32   42 : 32   43 : 32   44 : 33   45 : 32   47 : 50   48 : 52   49 : 53   50 : 54   51 : 55   52 : 55   53 : 55   54 : 56   55 : 57   56 : 58   57 : 59   58 : 60   60 : 62   61 : 63   62 : 64   63 : 65   64 : 66   65 : 68   66 : 69   67 : 69   68 : 69   69 : 70   70 : 71   71 : 72   72 : 73   73 : 74   74 : 75   76 : 87   77 : 88   78 : 89   81 : 77   82 : 78   83 : 79   84 : 80   85 : 81   86 : 82   87 : 82   88 : 83   89 : 84   90 : 85   92 : 87   93 : 90   94 : 91   95 : 92   96 : 93   97 : 94   98 : 95   99 : 96   100 : 97   101 : 97   102 : 97   103 : 98   104 : 99   105 : 100   106 : 101   108 : 103   109 : 104   110 : 106   111 : 107   112 : 108   113 : 110   115 : 109   116 : 112   117 : 113   118 : 114   119 : 115   120 : 116   121 : 117   122 : 118   123 : 119   125 : 133   127 : 137   128 : 139   129 : 140   133 : 141   134 : 143   135 : 144   137 : 157   138 : 158   139 : 159   142 : 146   143 : 147   144 : 148   145 : 149   146 : 150   147 : 151   148 : 152   149 : 154   150 : 155   152 : 157   153 : 160   154 : 161   155 : 162   156 : 163   157 : 165   158 : 167   159 : 168   160 : 169   161 : 170   162 : 172   163 : 175   164 : 176   166 : 178   167 : 181   168 : 182   169 : 183   170 : 184   171 : 185   172 : 194   173 : 196   176 : 199   177 : 200   178 : 202   (lines of this file with no VeriFast line: 10 (`#include <limits.h>`), 79 (`CERASTES_DECREASES(i);`), 114 (`CERASTES_DECREASES(cerastes_seq_len(node_values(current)))`), 130 (`if (x == INT_MAX) {`), 131 (`abort();`), 132 (`}`), 140 (`CERASTES_DECREASES(cerastes_seq_len(node_values(n)));`), 174 (`(void)tmp;`), 175 (`(void)tmp2;`))   (VeriFast lines with code or text and no line here: 1, 2, 3, 16, 17, 19, 20, 21, 22, 23, 24, 25, 26, 27, 35, 36, 37, 38, 39, 40, 42, 43, 44, 45, 46, 47, 48, 51, 105, 111, 121, 122, 124, 126, 127, 129, 130, 131, 134, 135, 138, 142, 153, 164, 166, 171, 173, 174, 179, 180, 186, 187, 188, 189, 190, 191, 192, 195, 197; blank lines apart)
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  int value;
  struct node *next;
};

struct list {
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

CERASTES_PREDICATE bool list(struct list *l)
{
  return cerastes_owns_block(l) && nodes(l->head);
}

CERASTES_PURE cerastes_seq(int) list_values(struct list *l)
    CERASTES_REQUIRES(list(l))
{
  return cerastes_unfolding(list(l), node_values(l->head));
}

struct list *create_list(void)
    CERASTES_ENSURES(r, list(r) && list_values(r) == cerastes_seq_empty(int))
{
  struct list *l = (struct list *)malloc(sizeof(struct list));
  if (l == NULL) {
    abort();
  }
  l->head = NULL;
  CERASTES_FOLD(nodes(NULL));
  CERASTES_FOLD(list(l));
  return l;
}

void addFirst(struct list *l, int x)
    CERASTES_REQUIRES(list(l))
    CERASTES_ENSURES(list(l) && list_values(l) == cerastes_seq_concat(cerastes_seq_of(int, x), cerastes_old_value(list_values(l))))
{
  CERASTES_UNFOLD(list(l));
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->value = x;
  n->next = l->head;
  l->head = n;
  CERASTES_FOLD(nodes(n));
  CERASTES_FOLD(list(l));
}

int nodes_ith(struct node *n, int i)
    CERASTES_REQUIRES(nodes(n) && 0 <= i && i < cerastes_seq_len(node_values(n)))
    CERASTES_ENSURES(r, nodes(n) && node_values(n) == cerastes_old_value(node_values(n)) && r == cerastes_seq_at(cerastes_old_value(node_values(n)), i))
    CERASTES_DECREASES(i);

int list_ith(struct list *l, int i)
    CERASTES_REQUIRES(list(l) && 0 <= i && i < cerastes_seq_len(list_values(l)))
    CERASTES_ENSURES(r, list(l) && list_values(l) == cerastes_old_value(list_values(l)) && r == cerastes_seq_at(cerastes_old_value(list_values(l)), i))
{
  CERASTES_UNFOLD(list(l));
  struct node *head = l->head;
  int tmp = nodes_ith(head, i);
  CERASTES_FOLD(list(l));
  return tmp;
}

int nodes_ith(struct node *n, int i)
{
  CERASTES_UNFOLD(nodes(n));
  if (i == 0) {
    int tmp = n->value;
    CERASTES_FOLD(nodes(n));
    return tmp;
  } else {
    struct node *next = n->next;
    int j = i - 1;
    int tmp = nodes_ith(next, j);
    CERASTES_FOLD(nodes(n));
    return tmp;
  }
}

void dispose_list(struct list *l)
    CERASTES_REQUIRES(list(l))
{
  CERASTES_UNFOLD(list(l));
  struct node *current = l->head;
  CERASTES_INVARIANT(nodes(current))
  CERASTES_DECREASES(cerastes_seq_len(node_values(current)))
  while (current != NULL) {
    CERASTES_UNFOLD(nodes(current));
    struct node *oldCurrent = current;
    current = current->next;
    free(oldCurrent);
  }
  CERASTES_UNFOLD(nodes(current));
  free(l);
}

typedef int fmap(int x);

int plusOne(int x)
    CERASTES_ENSURES(r, x < INT_MAX && r == x + 1)
{
  if (x == INT_MAX) {
    abort();
  }
  int tmp = x + 1;
  return tmp;
}

void maprec(struct node *n, fmap *f)
    CERASTES_REQUIRES(nodes(n) && f != NULL)
    CERASTES_ENSURES(nodes(n) && cerastes_seq_len(node_values(n)) == cerastes_seq_len(cerastes_old_value(node_values(n))))
    CERASTES_DECREASES(cerastes_seq_len(node_values(n)));

void map(struct list *l, fmap *f)
    CERASTES_REQUIRES(list(l) && f != NULL)
    CERASTES_ENSURES(list(l) && cerastes_seq_len(list_values(l)) == cerastes_seq_len(cerastes_old_value(list_values(l))))
{
  CERASTES_UNFOLD(list(l));
  struct node *head = l->head;
  maprec(head, f);
  CERASTES_FOLD(list(l));
}

void maprec(struct node *n, fmap *f)
{
  CERASTES_UNFOLD(nodes(n));
  if (n == NULL) {
    CERASTES_FOLD(nodes(n));
  } else {
    int newVal = f(n->value);
    n->value = newVal;
    struct node *next = n->next;
    maprec(next, f);
    CERASTES_FOLD(nodes(n));
  }
}

int main(void)
{
  struct list *l = create_list();
  addFirst(l, 5);
  addFirst(l, 10);
  map(l, plusOne);
  int tmp = list_ith(l, 0);
  int tmp2 = list_ith(l, 1);
  (void)tmp;
  (void)tmp2;
  dispose_list(l);
  return 0;
}
