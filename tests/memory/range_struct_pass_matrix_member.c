// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 11 (question 343, Part X): the explicit permission row of a structure pointer with a matrix member (the row's binding of the argument to a local, and the quantified row over the matrix's slots) exercised from C: the address of an element of a local array of such structures passed to a callee with no atom, under a loop, under a `?:`, as `v` itself; and a NULL and a `?:` argument that verify (audit round X, probes b01, b02, b05, c01)
// Pre-registered from record 0065 item 11 (Part X), before any run: verifies in both modes. UNSURE: gw(NULL) with a matrix-member structure (the audit probed NULL only for a structure without a matrix)
#include <cerastes.h>
#include <stddef.h>

struct W {
  int n;
  int m[2][2];
};

void gw(struct W *)
{
  (void)0;
}

int hw(struct W *)
{
  return 0;
}

void pass_elements(void)
{
  struct W v[2];
  gw(&v[0]);
  gw(&v[1]);
  gw(v);
}

void pass_loop(void)
{
  struct W v[2];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    gw(&v[i]);
    i = i + 1;
  }
}

int pass_cond(int c)
{
  struct W v[2];
  gw(c ? &v[0] : &v[1]);
  if (c && hw(&v[1])) {
    return 1;
  }
  int z = c ? hw(&v[0]) : hw(&v[1]);
  return z;
}

void pass_null(int c)
{
  struct W v[2];
  gw(NULL);
  gw(c ? &v[0] : NULL);
}
