// expect: rejected cerastes-unsupported_expression @ L91
// expect: rejected cerastes-unsupported_expression @ L99
// expect: rejected cerastes-unsupported_expression @ L107
// expect: rejected cerastes-unsupported_expression @ L115
// expect: rejected cerastes-unsupported_expression @ L123
// expect: rejected cerastes-unsupported_expression @ L130
// expect: rejected cerastes-unsupported_expression @ L138
// expect: rejected cerastes-unsupported_expression @ L148
// expect: rejected cerastes-unsupported_expression @ L157
// expect: rejected cerastes-unsupported_expression @ L166
// expect: rejected cerastes-unsupported_expression @ L174
// expect: rejected cerastes-unsupported_expression @ L181
// expect: rejected cerastes-unsupported_expression @ L190
// mode: c23, c++20
// twin: tests/memory/pred_arg_arithmetic.c
// Pins: record 0076 item 20, "Refused as before" (M8): an assignment, `++`, `--`, `+=`, a comma, a call, an address, an aggregate, a marked variable, pointer arithmetic (also under `*`), array decay and a pointer cast as the argument of a call whose contract holds an instance; one refusal per function, at the argument
// Pre-registered from record 0076 item 20 before Part A's code (session 6); the program or its expectation was corrected after its first run (question 160)
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

CERASTES_PURE int cell_val(struct cell *c)
    CERASTES_REQUIRES(cell(c))
{
  return cerastes_unfolding(cell(c), c->x);
}

struct cell *create_cell(void)
    CERASTES_ENSURES(r, cell(r))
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
    CERASTES_REQUIRES(cell(c) && -1000 <= v && v <= 1000)
    CERASTES_ENSURES(cell(c) && cell_val(c) == v)
{
  CERASTES_UNFOLD(cell(c));
  c->x = v;
  CERASTES_FOLD(cell(c));
}

void cell_dispose(struct cell *c)
    CERASTES_REQUIRES(cell(c))
{
  CERASTES_UNFOLD(cell(c));
  free(c);
}

struct pos {
  int v;
};

void take_pointer(struct cell *c, [[maybe_unused]] int *p)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
}

void take_pos(struct cell *c, [[maybe_unused]] struct pos s)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
}

int one(void)
{
  return 1;
}

void assignment(struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
  [[maybe_unused]] int k = 0;
  cell_set(c, k = 1);  // <- here
}

void post_increment(struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
  int k = 0;
  cell_set(c, k++);  // <- here
}

void pre_decrement(struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
  int k = 0;
  cell_set(c, --k);  // <- here
}

void compound_assignment(struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
  int k = 0;
  cell_set(c, k += 2);  // <- here
}

void comma(struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
  int k = 0;
  cell_set(c, (k = 1, k));  // <- here
}

void call(struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
  cell_set(c, one() + 1);  // <- here
}

void address(struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
  int k = 0;
  take_pointer(c, &k);  // <- here
}

void aggregate(struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
  struct pos s;
  s.v = 1;
  struct pos *p = &s;
  take_pos(c, *p);  // <- here
}

void marked_variable(struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
  CERASTES_UNINIT int k;
  k = 1;
  cell_set(c, k);  // <- here
}

void pointer_arithmetic(struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
  int a[2] = {1, 2};
  int *p = &a[0];
  take_pointer(c, p + 1);  // <- here
}

void array_decay(struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
  int a[2] = {1, 2};
  take_pointer(c, a);  // <- here
}

void pointer_cast(struct cell *c, unsigned *u)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
  take_pointer(c, (int *)u);  // <- here
}

void indirect_of_a_sum(struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
  int a[2] = {1, 2};
  int *p = &a[0];
  cell_set(c, *(p + 1));  // <- here
}
