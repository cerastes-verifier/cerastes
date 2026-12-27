// expect: rejected cerastes-unsupported_expression @ L28
// expect: rejected cerastes-unsupported_expression @ L40
// expect: rejected cerastes-unsupported_expression @ L52
// expect: rejected cerastes-unsupported_annotation @ L64
// expect: rejected cerastes-unsupported_annotation @ L76
// expect: rejected cerastes-forall_function @ L93
// expect: rejected cerastes-pure_function @ L105
// expect: rejected cerastes-pure_function @ L113
// mode: c23, c++20
// twin: tests/memory/forall_struct_leaf_kinds.c
// Pins: 0082 item 1 (F1a): the forms that stay refused: the address of an element or of a member as a value (p[i].next == &p[i + 1], &p[i].x, p + i), a load in the chain (p[i].next->x), a whole structure through `?:` (refused as a member of a temporary; no source form was found that reaches the message for a whole structure read as a value, which the self-test holds), an owning member of the element, a quantifier's function over structures that is also applied as a pure function, a pure function's own contract over one (refused for its structure pointer parameter)
// Pre-registered from record 0082 item 1 (F1a), before the code
#include <cerastes.h>
#include <stddef.h>

struct N {
  int x;
  struct N *next;
  int *self;
};

CERASTES_PURE bool next_is_next(int i, const struct N *p, int n)
{
  return !(0 <= i && i < n - 1) || p[i].next == &p[i + 1];
}

void element_address(const struct N *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_forall(next_is_next, p, n)) // <- here
{
  (void)p;
  (void)n;
}

CERASTES_PURE bool self_is_x(int i, const struct N *p, int n)
{
  return !(0 <= i && i < n) || p[i].self == &p[i].x;
}

void member_address(const struct N *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_forall(self_is_x, p, n)) // <- here
{
  (void)p;
  (void)n;
}

CERASTES_PURE bool next_is_sum(int i, const struct N *p, int n)
{
  return !(0 <= i && i < n) || p[i].next == p + i;
}

void pointer_sum(const struct N *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_forall(next_is_sum, p, n)) // <- here
{
  (void)p;
  (void)n;
}

CERASTES_PURE bool next_x_pos(int i, const struct N *p, int n)
{
  return !(0 <= i && i < n) || p[i].next->x > 0;
}

void loaded_chain(const struct N *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_forall(next_x_pos, p, n)) // <- here
{
  (void)p;
  (void)n;
}

CERASTES_PURE bool whole_pos(int i, const struct N *p, int n)
{
  return !(0 <= i && i < n) || (p[i].x > 0 ? p[i] : p[0]).x > 0;
}

void whole_value(const struct N *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 < n && cerastes_forall(whole_pos, p, n)) // <- here
{
  (void)p;
  (void)n;
}

struct O {
  int *q CERASTES_OWNING;
  int k;
};

CERASTES_PURE bool k_pos(int i, const struct O *p, int n)
{
  return !(0 <= i && i < n) || p[i].k > 0;
}

void owning_member(const struct O *p, int n)
    CERASTES_REQUIRES(cerastes_forall(k_pos, p, n)) // <- here
{
  (void)p;
  (void)n;
}

CERASTES_PURE bool x_pos(int i, const struct N *p, int n)
{
  return !(0 <= i && i < n) || p[i].x > 0;
}

void applied(const struct N *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 < n && cerastes_forall(x_pos, p, n) && x_pos(0, p, n)) // <- here
{
  (void)p;
  (void)n;
}

CERASTES_PURE bool y_nonneg(int i, const struct N *p, int n) { return !(0 <= i && i < n) || p[i].x >= 0; }

CERASTES_PURE int own_contract(const struct N *p, int n) // <- here
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_forall(y_nonneg, p, n))
{
  return n;
}
