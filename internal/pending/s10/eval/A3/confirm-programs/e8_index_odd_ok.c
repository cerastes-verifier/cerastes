#include <cerastes.h>
struct E { int m; int k; };
#define V4 struct E v[4] = {{1, 0}, {2, 0}, {3, 0}, {4, 0}};
int i_if_step(void) { V4 int i = 1; int c = 0;
  CERASTES_INVARIANT(1 <= i && i <= 4 && 0 <= c && c <= 4) CERASTES_DECREASES(4 - c)
  while (c < 4) { if (i < 4) { v[i].m = 9; i = i + 1; } c = c + 1; }
  CERASTES_CHECK(v[0].m == 1); return 0; }
int i_inner_step(void) { V4 int i = 1; int c = 0;
  CERASTES_INVARIANT(1 <= i && i <= 4 && 0 <= c && c <= 2) CERASTES_DECREASES(2 - c)
  while (c < 2) {
    CERASTES_INVARIANT(1 <= i && i <= 4) CERASTES_DECREASES(4 - i)
    while (i < 4) { v[i].m = 9; i = i + 1; }
    c = c + 1; }
  CERASTES_CHECK(v[0].m == 1); return 0; }
int i_cond_step(void) { V4 int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= 3) CERASTES_DECREASES(4 - i)
  while (i++ < 3) { v[i].m = 9; }
  return 0; }
int i_unsigned(unsigned s) CERASTES_REQUIRES(s < 4u) { V4 unsigned i = s;
  CERASTES_INVARIANT(i <= 5u) CERASTES_DECREASES(5u - i)
  while (i < 4u) { v[i].m = 9; i = i + 2u; }
  return 0; }
int i_reset(void) { V4 int i = 1; int c = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && 0 <= c && c <= 4) CERASTES_DECREASES(4 - c)
  while (c < 4) { v[i].m = 9; i = i + 1; if (i == 4) { i = 0; } c = c + 1; }
  return 0; }
int i_uchar(void) { V4 unsigned char i = 1;
  CERASTES_INVARIANT(1 <= i && i <= 4) CERASTES_DECREASES(4 - i)
  while (i < 4) { v[i].m = 9; i = (unsigned char)(i + 1); }
  CERASTES_CHECK(v[0].m == 1); return 0; }
int i_bound_changes(int s) CERASTES_REQUIRES(0 <= s && s <= 2) { V4 int i = s; int j = s;
  CERASTES_INVARIANT(s <= i && i <= 4 && j == i) CERASTES_DECREASES(4 - i)
  while (i < 4) { v[i].m = 9; v[j].k = 7; i = i + 1; j = j + 1; }
  CERASTES_CHECK(s == 0 || (v[0].m == 1 && v[0].k == 0)); return 0; }
int i_continue(void) { V4 int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= 4) CERASTES_DECREASES(4 - i)
  for (; i < 4; i++) { if (i == 2) { continue; } v[i].m = 9; }
  CERASTES_CHECK(v[0].m == 1); return 0; }
int main(void) { return 0; }
