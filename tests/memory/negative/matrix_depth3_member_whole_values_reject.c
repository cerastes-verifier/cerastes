// expect: rejected cerastes-unsupported_type @ L28
// expect: rejected cerastes-unsupported_type @ L37
// expect: rejected cerastes-unsupported_type @ L45
// expect: rejected cerastes-unsupported_type @ L53
// expect: rejected cerastes-unsupported_type @ L60
// expect: rejected cerastes-unsupported_type @ L67
// mode: c23, c++20
// twin: tests/memory/matrix_depth3_member_through_pointer.c
// Pins: record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]) (not built: whole structure values, question 396): an element of an array of structures with a matrix member is never read or written as a whole, in every position: a copy out, a copy in, a copy between elements, a by-value argument, a by-value result, an initializer from an element: each rejected at its C line (unsupported_type, the message naming item 13); reading or writing the cells one by one is the ordinary access
// Pre-registered from record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]) and question 396's predicate (the encoder's rejection is the only one, in every position), before any run: each marked line is the one error of its function
#include <cerastes.h>

struct W {
  int n;
  int m[2][2];
};

int take(struct W w)
{
  return w.n;
}

int elem_to_local(int i)
    CERASTES_REQUIRES(0 <= i && i < 2)
{
  struct W v[2] = {{0, {{0, 0}, {0, 0}}}, {0, {{0, 0}, {0, 0}}}};
  struct W t = {0, {{0, 0}, {0, 0}}};
  t = v[i];  // <- here
  return t.n;
}

int local_to_elem(int i)
    CERASTES_REQUIRES(0 <= i && i < 2)
{
  struct W v[2] = {{0, {{0, 0}, {0, 0}}}, {0, {{0, 0}, {0, 0}}}};
  struct W t = {0, {{0, 0}, {0, 0}}};
  v[i] = t;  // <- here
  return v[0].n;
}

int elem_to_elem(int i, int j)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 2)
{
  struct W v[2] = {{0, {{0, 0}, {0, 0}}}, {0, {{0, 0}, {0, 0}}}};
  v[i] = v[j];  // <- here
  return v[0].n;
}

int pass_elem(int i)
    CERASTES_REQUIRES(0 <= i && i < 2)
{
  struct W v[2] = {{0, {{0, 0}, {0, 0}}}, {0, {{0, 0}, {0, 0}}}};
  return take(v[i]);  // <- here
}

struct W return_elem(int i)
    CERASTES_REQUIRES(0 <= i && i < 2)
{
  struct W v[2] = {{0, {{0, 0}, {0, 0}}}, {0, {{0, 0}, {0, 0}}}};
  return v[i];  // <- here
}

int init_from_elem(int i)
    CERASTES_REQUIRES(0 <= i && i < 2)
{
  struct W v[2] = {{0, {{0, 0}, {0, 0}}}, {0, {{0, 0}, {0, 0}}}};
  struct W t = v[i];  // <- here
  return t.n;
}
