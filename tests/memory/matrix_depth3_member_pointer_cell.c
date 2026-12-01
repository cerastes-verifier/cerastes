// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]) and question 392's family: a pointer to a cell of an array of structures, chosen between the cell and another object, and a callee-less atom beside the array: with owns(*q) the write through q is the atom's cell and the matrix keeps its value; q = c ? &v[0].m[0][0] : &x points at exactly one of the two
// Pre-registered from record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]) and question 392; measured on the audit probes ok_atomed_beside and ok_pick, before any run: verifies
#include <cerastes.h>

struct WF {
  int m[2][3];
  int n;
};

int atomed_beside(int *q)
    CERASTES_REQUIRES(cerastes_owns(*q))
    CERASTES_ENSURES(r, cerastes_owns(*q) && r == 3)
{
  struct WF v[2] = {};
  v[0].m[0][0] = 3;
  *q = 1;
  CERASTES_CHECK(v[0].m[0][0] == 3 && v[0].n == 0);
  return v[0].m[0][0];
}

int pick(int c)
    CERASTES_ENSURES(r, r == 5)
{
  struct WF v[2] = {};
  int x = 0;
  int *q = c ? &v[0].m[0][0] : &x;
  *q = 5;
  CERASTES_CHECK(c ? v[0].m[0][0] == 5 && x == 0 : x == 5 && v[0].m[0][0] == 0);
  return *q;
}
