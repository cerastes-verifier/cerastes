#include <cerastes.h>
#include <stdlib.h>
struct S { int x; int y; int a[3]; };
long f0(void) { struct S s; int *p = &s.x; int *q = p; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1) CERASTES_INVARIANT(p <= q)
  CERASTES_DECREASES(1 - i) while (i < 1) { q = &s.y; i++; }
  return q - p; }
long f1(void) { struct S s; int *p = &s.x; int *q = p; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1) CERASTES_INVARIANT(!!(p <= q))
  CERASTES_DECREASES(1 - i) while (i < 1) { q = &s.y; i++; }
  return q - p; }
long f2(void) { struct S s; int *p = &s.x; int *q = p; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1) CERASTES_INVARIANT(p <= q)
  CERASTES_DECREASES(1 - i) while (i < 1) { i++; q = &s.y; continue; }
  return q - p; }
long f3(void) { struct S s; int *p = &s.x; int *q = p; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1) CERASTES_INVARIANT(!!(p <= q))
  CERASTES_DECREASES(1 - i) while (i < 1) { i++; q = &s.y; continue; }
  return q - p; }
long f4(void) { struct S s; int *p = &s.x; int *q = p; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1) CERASTES_INVARIANT(p <= q)
  CERASTES_DECREASES(1 - i) do { q = &s.y; i++; } while (i < 1);
  return q - p; }
long f5(void) { struct S s; int *p = &s.x; int *q = p; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1) CERASTES_INVARIANT(!!(p <= q))
  CERASTES_DECREASES(1 - i) do { q = &s.y; i++; } while (i < 1);
  return q - p; }
long f6(void) { struct S s; int *p = &s.x; int *q = p; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1) CERASTES_INVARIANT(p <= q)
  CERASTES_DECREASES(1 - i) for (; i < 1; q = &s.y) { i++; }
  return q - p; }
long f7(void) { struct S s; int *p = &s.x; int *q = p; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1) CERASTES_INVARIANT(!!(p <= q))
  CERASTES_DECREASES(1 - i) for (; i < 1; q = &s.y) { i++; }
  return q - p; }
long f8(void) { struct S s; int *p = &s.x; int *q = p; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1) CERASTES_INVARIANT(p <= q)
  CERASTES_DECREASES(1 - i) while (i < 1) { i++; if (i == 1) { q = &s.y; break; } }
  return q - p; }
long f9(void) { struct S s; int *p = &s.x; int *q = p; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1) CERASTES_INVARIANT(!!(p <= q))
  CERASTES_DECREASES(1 - i) while (i < 1) { i++; if (i == 1) { q = &s.y; break; } }
  return q - p; }
long f10(void) { struct S s; int *p = &s.x; int *q = p; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1) CERASTES_INVARIANT(p <= q)
  CERASTES_DECREASES(1 - i) while (i < 1) { int j = 0; CERASTES_INVARIANT(0 <= j && j <= 1) CERASTES_DECREASES(1 - j) while (j < 1) { j++; q = &s.y; } i++; }
  return q - p; }
long f11(void) { struct S s; int *p = &s.x; int *q = p; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1) CERASTES_INVARIANT(!!(p <= q))
  CERASTES_DECREASES(1 - i) while (i < 1) { int j = 0; CERASTES_INVARIANT(0 <= j && j <= 1) CERASTES_DECREASES(1 - j) while (j < 1) { j++; q = &s.y; } i++; }
  return q - p; }
int main(void) { return 0; }
