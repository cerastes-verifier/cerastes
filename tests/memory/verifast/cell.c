// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pre-registered from record 0069 items 3 to 10 and the plan's section 5 Part C, before any run: verifies in both modes (the seven functions of VeriFast's cell.c over `cell(c)` and the getter `cell_value(c)`)
// Port of VeriFast's examples/cell.c (~/Documents/verifast at 0fb63506) to cerastes (record 0069, M4.5f1).
// Adaptation: `#include "stdlib.h"` is `<cerastes.h>` and `<stdlib.h>` (vlibc's contracts); `predicate cell(struct cell* c, int v) = c->x |-> v &*& malloc_block_cell(c);` is the value-less predicate `cell(c)` over `cerastes_owns_block(c)` (a predicate owns one allocation: record 0069 item 1) and the getter `cell_value(c)`, a `pure` function that reads the value under `cerastes_unfolding(cell(c), c->x)` (item 8); `cell(c, v)` is `cell(c) && cell_value(c) == v`, `cell(c, _)` is `cell(c)`, and the ghosts `?x`, `?v`, `?v1`, `?v2` bound by `requires` are `cerastes_old_value(cell_value(c))` in the `ensures` (item 10); `struct cell* create_cell()` is `(void)`, `malloc(sizeof(struct cell))` is converted by a C cast (C++ needs one) and `c == 0` is `c == NULL`; `//@ open cell(c, _);` and `//@ close cell(c, v);` are `CERASTES_UNFOLD(cell(c));` and `CERASTES_FOLD(cell(c));`; `cell_inc` gains `0 <= cell_value(c) && cell_value(c) <= 1000 && 0 <= v && v <= 1000` in its `requires` because cerastes checks `c->x += v` for overflow (VeriFast reports `cell.c(37,8-10): error: Potential arithmetic underflow` on `c->x += v` with its default options and verifies the example only under `-disable_overflow_check`); `cell_get`'s `return c->x;` is followed in VeriFast by a `close` that is dead code after the `return`, so the port reads the value into a local, folds, and returns it; `//@ ensures true;` of `cell_dispose` and `//@ requires true; ensures true;` of `main` are absent, and `create_cell`'s `//@ requires true;` is absent while its `//@ ensures cell(result, 0);` is ported (`cell(r) && cell_value(r) == 0`); `if(c == 0) abort();` has braces around `abort();`; `assert(tmp == 10);` is `CERASTES_CHECK(tmp == 10);` and `(void)tmp;` is added because the ordinary compilers warn about a local that only an annotation reads (the file is `native-ok`); `int main()` is `int main(void)`.
// Left out: nothing of the program; VeriFast's `cell(c, v)` carries the value as a parameter, which cerastes's predicates cannot (question 548: no value parameter of a predicate; M8, question 576), so the value is stated through the getter.
// Line map (this file : VeriFast's):  9 : 1   12 : 3   13 : 4   14 : 5   16 : 8   18 : 9   24 : 9   27 : 12   28 : 14   30 : 16   31 : 17   34 : 18   35 : 19   36 : 20   39 : 23   40 : 24   41 : 25   43 : 27   44 : 28   45 : 29   46 : 30   48 : 32   49 : 33   50 : 34   52 : 36   53 : 37   54 : 38   55 : 39   57 : 41   58 : 42   59 : 43   61 : 45   62 : 46   63 : 47   64 : 46   65 : 48   67 : 50   68 : 51   69 : 52   71 : 54   72 : 55   73 : 56   74 : 57   75 : 58   77 : 60   78 : 61   80 : 64   81 : 65   82 : 66   84 : 68   86 : 72   87 : 73   89 : 75   90 : 76   92 : 78   94 : 80   95 : 81   97 : 83   98 : 84   99 : 86
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

CERASTES_PURE int cell_value(struct cell *c)
    CERASTES_REQUIRES(cell(c))
{
  return cerastes_unfolding(cell(c), c->x);
}

struct cell *create_cell(void)
    CERASTES_ENSURES(r, cell(r) && cell_value(r) == 0)
{
  struct cell *c = (struct cell *)malloc(sizeof(struct cell));
  if (c == NULL) {
    abort();
  }
  c->x = 0;
  CERASTES_FOLD(cell(c));
  return c;
}

void cell_set(struct cell *c, int v)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c) && cell_value(c) == v)
{
  CERASTES_UNFOLD(cell(c));
  c->x = v;
  CERASTES_FOLD(cell(c));
}

void cell_inc(struct cell *c, int v)
    CERASTES_REQUIRES(cell(c) && 0 <= cell_value(c) && cell_value(c) <= 1000 && 0 <= v && v <= 1000)
    CERASTES_ENSURES(cell(c) && cell_value(c) == cerastes_old_value(cell_value(c)) + v)
{
  CERASTES_UNFOLD(cell(c));
  c->x += v;
  CERASTES_FOLD(cell(c));
}

int cell_get(struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(r, cell(c) && r == cerastes_old_value(cell_value(c)) && cell_value(c) == r)
{
  CERASTES_UNFOLD(cell(c));
  int v = c->x;
  CERASTES_FOLD(cell(c));
  return v;
}

void cell_swap(struct cell *c1, struct cell *c2)
    CERASTES_REQUIRES(cell(c1) && cell(c2))
    CERASTES_ENSURES(cell(c1) && cell(c2) && cell_value(c1) == cerastes_old_value(cell_value(c2)) && cell_value(c2) == cerastes_old_value(cell_value(c1)))
{
  int tmp1 = cell_get(c1);
  int tmp2 = cell_get(c2);
  cell_set(c1, tmp2);
  cell_set(c2, tmp1);
}

void cell_dispose(struct cell *c)
    CERASTES_REQUIRES(cell(c))
{
  CERASTES_UNFOLD(cell(c));
  free(c);
}

int main(void)
{
  struct cell *c1 = create_cell();
  struct cell *c2 = create_cell();

  cell_set(c1, 5);
  cell_set(c2, 10);

  cell_swap(c1, c2);

  int tmp = cell_get(c1);
  CERASTES_CHECK(tmp == 10);
  (void)tmp;
  cell_dispose(c1);
  cell_dispose(c2);
  return 0;
}
