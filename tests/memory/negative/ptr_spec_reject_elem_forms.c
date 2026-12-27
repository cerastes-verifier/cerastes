// expect: rejected cerastes-unsupported_annotation @ L23
// expect: rejected cerastes-unsupported_annotation @ L30
// expect: rejected cerastes-unsupported_annotation @ L37
// expect: rejected cerastes-unsupported_annotation @ L45
// expect: rejected cerastes-unsupported_annotation @ L52
// expect: rejected cerastes-unsupported_annotation @ L60
// record 0078 item 3 (S15, question 1522): L67 (an owning atom over a pointer to `const`) is accepted now
// expect: rejected cerastes-unsupported_annotation @ L74
// expect: rejected cerastes-unsupported_annotation @ L81
// expect: rejected cerastes-unsupported_annotation @ L88
// mode: c23, c++20
// twin: tests/memory/ptr_spec_elem_atom_get_set.c
// Pins: 0065 items 1, 8 and 9 (merged from session 2's elem_atom_forms and elem_atom_live pins, probe-confirmed by edg-backend report 5): what an element atom may not be: an atom on one MEMBER of an element (owns(p[1].x): the whole element is owned, M8), beside owns(*p) or owns_range(p, n) (one atom per parameter, M4.8), two elements, an ensures on another element than the requires' (partner differs), an index that is the result, an owns of a const pointee; live of an element or of an offset pointer (live(p[1]), live(p + 1), live(&p[1]): M8, question 496)
// Pre-registered from record 0065 (Part C), before any run: rejected at each marked line; the drafts merged here and what each was pre-registered as: ptr_spec_reject_elem_atom_forms.c: from record 0065 items 8 to 10 (Part C, session 2 draft), before any run: rejected at each marked line (edg-backend report 5 probes e08, e09, e10, e11, e20, e19, e13 (gate open)) || ptr_spec_reject_elem_atom_live.c: from record 0065 items 8 to 10 (Part C, session 2 draft), before any run: rejected at each marked line (edg-backend report 5 probes e05, e06, e07 (gate open))
#include <cerastes.h>

struct S {
  int x;
  int y;
};

int f_member(struct S *p, int n)
    CERASTES_REQUIRES(n > 2 && cerastes_owns(p[1].x))  // <- here
{
  (void)p;
  return 0;
}

int f_beside_cell(int *p, int n)
    CERASTES_REQUIRES(n > 2 && cerastes_owns(*p) && cerastes_owns(p[1]))  // <- here
{
  (void)p;
  return 0;
}

int f_two_elements(int *p, int n)
    CERASTES_REQUIRES(n > 2 && cerastes_owns(p[1]) && cerastes_owns(p[2]))  // <- here
{
  (void)p;
  return 0;
}

int f_pair_differs(int *p, int n)
    CERASTES_REQUIRES(n > 2 && cerastes_owns(p[1]))
    CERASTES_ENSURES(cerastes_owns(p[2]))  // <- here
{
  (void)p;
  return 0;
}

int f_beside_range(int *p, int n)
    CERASTES_REQUIRES(n > 2 && cerastes_owns_range(p, n) && cerastes_owns(p[1]))  // <- here
{
  (void)p;
  return 0;
}

int f_result_index(int *p, int n)
    CERASTES_REQUIRES(n > 2 && cerastes_owns(p[1]))
    CERASTES_ENSURES(r, cerastes_owns(p[r]))  // <- here
{
  (void)p;
  return 1;
}

int f_const(const int *p, int n)
    CERASTES_REQUIRES(n > 2 && cerastes_owns(p[1]))
{
  (void)p;
  return 0;
}

int live_elem(int *p, int n)
    CERASTES_REQUIRES(n > 2 && cerastes_live(p[1]))  // <- here
{
  (void)p;
  return 0;
}

int live_add(int *p, int n)
    CERASTES_REQUIRES(n > 2 && cerastes_live(p + 1))  // <- here
{
  (void)p;
  return 0;
}

int live_addr(int *p, int n)
    CERASTES_REQUIRES(n > 2 && cerastes_live(&p[1]))  // <- here
{
  (void)p;
  return 0;
}
