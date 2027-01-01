#include <cerastes.h>
struct E { int m; int k; };
struct R { int r[2][2]; int z; };
#define L14 CERASTES_INVARIANT(1 <= i && i <= 4) CERASTES_DECREASES(4 - i)
#define V4 struct E v[4] = {{1, 0}, {2, 0}, {3, 0}, {4, 0}}; int i = 1;
void setE(struct E *e) CERASTES_REQUIRES(cerastes_owns(*e)) CERASTES_ENSURES(cerastes_owns(*e)) { e->m = 9; }
void setHv(struct E *e, int n) CERASTES_REQUIRES(cerastes_owns_range(e, n)) CERASTES_ENSURES(cerastes_owns_range(e, n)) { if (n > 0) { e[0].m = 9; } }
int d_minus1(void) { V4
  L14 while (i < 4) { v[i - 1].m = 9; i = i + 1; }
  CERASTES_CHECK(v[0].m == 1); return 0; }
int d_const(void) { V4
  L14 while (i < 4) { v[i].m = 8; v[0].m = 9; i = i + 1; }
  CERASTES_CHECK(v[0].m == 1); return 0; }
int d_alias(void) { V4 struct E *p = &v[0];
  L14 while (i < 4) { v[i].m = 8; p->m = 9; i = i + 1; }
  CERASTES_CHECK(v[0].m == 1); return 0; }
int d_alias_leaf(void) { V4 int *p = &v[0].m;
  L14 while (i < 4) { v[i].m = 8; *p = 9; i = i + 1; }
  CERASTES_CHECK(v[0].m == 1); return 0; }
int d_struct_store(void) { V4 struct E z = {9, 9}; struct E *p = v;
  L14 while (i < 4) { v[i].m = 8; *p = z; i = i + 1; }
  CERASTES_CHECK(v[0].m == 1); return 0; }
int d_callee(void) { V4
  L14 while (i < 4) { v[i].m = 8; setE(&v[0]); i = i + 1; }
  CERASTES_CHECK(v[0].m == 1); return 0; }
int d_callee_range(void) { V4
  L14 while (i < 4) { v[i].m = 8; setHv(v, 4); i = i + 1; }
  CERASTES_CHECK(v[0].m == 1); return 0; }
int d_nested(void) { V4 int j = 0;
  CERASTES_INVARIANT(0 <= j && j <= 2 && 0 <= i && i <= 4) CERASTES_DECREASES(2 - j)
  while (j < 2) {
    CERASTES_INVARIANT(0 <= i && i <= 4) CERASTES_DECREASES(4 - i)
    while (i < 4) { v[i].m = 9; i = i + 1; }
    i = 0; j = j + 1; }
  CERASTES_CHECK(v[0].m == 1); return 0; }
int d_param(struct E *a, int n) CERASTES_REQUIRES(n == 4 && cerastes_owns_range(a, n) && a[0].m == 1) CERASTES_ENSURES(cerastes_owns_range(a, n)) { int i = 1; struct E *q = a + 1;
  L14 while (i < 4) { q[-1].m = 9; i = i + 1; }
  CERASTES_CHECK(a[0].m == 1); return 0; }
int d_range(int *a, int n) CERASTES_REQUIRES(n == 4 && cerastes_owns_range(a, n) && a[0] == 1) CERASTES_ENSURES(cerastes_owns_range(a, n)) { int i = 1; int *q = a + 2;
  L14 while (i < 4) { *(q - 2) = 9; i = i + 1; }
  CERASTES_CHECK(a[0] == 1); return 0; }
int d_matrix(void) { int m[2][2] = {{1, 2}, {3, 4}}; int i = 1;
  L14 while (i < 4) { m[0][1] = 9; i = i + 1; }
  CERASTES_CHECK(m[0][1] == 2); return 0; }
int d_matrix_row(void) { int m[2][2] = {{1, 2}, {3, 4}}; int *r = m[1]; int i = 1;
  L14 while (i < 4) { r[0] = 9; i = i + 1; }
  CERASTES_CHECK(m[1][0] == 3); return 0; }
int d_member_matrix(void) { struct R s = {{{1, 2}, {3, 4}}, 5}; int i = 1;
  L14 while (i < 4) { s.r[1][0] = 9; i = i + 1; }
  CERASTES_CHECK(s.r[1][0] == 3); return 0; }
int main(void) { return 0; }
