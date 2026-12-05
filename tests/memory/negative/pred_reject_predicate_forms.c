// expect: rejected cerastes-predicate @ L70
// expect: rejected cerastes-predicate @ L72
// expect: rejected cerastes-predicate @ L77
// expect: rejected cerastes-predicate @ L82
// expect: rejected cerastes-predicate @ L87
// expect: rejected cerastes-predicate @ L92
// expect: rejected cerastes-predicate @ L97
// expect: rejected cerastes-predicate @ L103
// expect: rejected cerastes-predicate @ L108
// expect: rejected cerastes-unsupported_attribute @ L108
// mode: c23, c++20
// twin: tests/memory/pred_create_dispose.c
// Pins: 0069 item 1 (homes as the encoder's texts name them: no body M8 [M6's manifest], variadic M8, a value parameter M4.5f2 [question 548], a `const` pointee M8 [a fraction of an instance], a pointer to a pointer M4.5f2, a block through an offset M4.5f2, another body M4.5f2, no parameter M8, weak M8); audit A should-fix 2 (`judge_predicate`); the array, pointer-member, structure-member and `owning`-member forms are pred_reject_*_member_block.c, the value clause, condition and recursion are pred_reject_body_*.c
// Pre-registered from record 0069 item 1 and audit A should-fix 2, before any run; item 1's refusals of a read predicate's declaration, one per predicate (invariant 2): a predicate with no body, variadic, a value (non-pointer) parameter, a `const` pointee, a pointer to a pointer, a block atom reached through an offset, a body that is not `return cerastes_owns_block(p);`, no parameter: tag `predicate` at the predicate, once each (UNSURE: the weak predicate draws a second refusal, `unsupported_attribute`, at the same line, so it is expected twice there)
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

CERASTES_PREDICATE bool icell(int *p)
{
  return cerastes_owns_block(p);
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
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
  CERASTES_UNFOLD(cell(c));
  c->x = v;
  CERASTES_FOLD(cell(c));
}

int cell_get(struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
  CERASTES_UNFOLD(cell(c));
  int v = c->x;
  CERASTES_FOLD(cell(c));
  return v;
}

void cell_dispose(struct cell *c)
    CERASTES_REQUIRES(cell(c))
{
  CERASTES_UNFOLD(cell(c));
  free(c);
}

CERASTES_PREDICATE bool no_body(struct cell *c);  // <- here

CERASTES_PREDICATE bool variadic(struct cell *c, ...)  // <- here
{
  return cerastes_owns_block(c);
}

CERASTES_PREDICATE bool value_parameter(int v)  // <- here
{
  return v > 0;
}

CERASTES_PREDICATE bool const_pointee(const struct cell *c)  // <- here
{
  return cerastes_owns_block(c);
}

CERASTES_PREDICATE bool pointer_to_pointer(struct cell **c)  // <- here
{
  return cerastes_owns_block(c);
}

CERASTES_PREDICATE bool offset_block(struct cell *c)  // <- here
{
  return cerastes_owns_block(c + 1);
}

CERASTES_PREDICATE bool other_body(struct cell *c)  // <- here
{
  (void)c;
  return cerastes_owns_block((struct cell *)0);
}

CERASTES_PREDICATE bool no_parameter(void)  // <- here
{
  return cerastes_owns_block((struct cell *)0);
}

__attribute__((weak)) CERASTES_PREDICATE bool weak_predicate(struct cell *c)  // <- here
{
  return cerastes_owns_block(c);
}

void use_no_body(struct cell *c)
    CERASTES_REQUIRES(no_body(c))
{
  (void)c;
}

void use_variadic(struct cell *c)
    CERASTES_REQUIRES(variadic(c))
{
  (void)c;
}

void use_value(int v)
    CERASTES_REQUIRES(value_parameter(v))
{
  (void)v;
}

void use_const(const struct cell *k)
    CERASTES_REQUIRES(const_pointee(k))
{
  (void)k;
}

void use_pointer_to_pointer(struct cell **pp)
    CERASTES_REQUIRES(pointer_to_pointer(pp))
{
  (void)pp;
}

void use_offset(struct cell *c)
    CERASTES_REQUIRES(offset_block(c))
{
  (void)c;
}

void use_other(struct cell *c)
    CERASTES_REQUIRES(other_body(c))
{
  (void)c;
}

void use_none(void)
    CERASTES_REQUIRES(no_parameter())
{
}

void use_weak(struct cell *c)
    CERASTES_REQUIRES(weak_predicate(c))
{
  (void)c;
}
