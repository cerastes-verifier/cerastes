// expect: error check @ L40
// expect: error null-dereference @ L64
// expect: error lifetime @ L91
// expect: error permission @ L107
// expect: error uninitialized @ L107
// expect: error check @ L131
// mode: c23, c++20
// twin: tests/memory/fnptr_join_element_lend.c
// Pins: Audit M S1 (p8_bad.c; expectations from the auditor's c23 observations on the merge commit b0b4fb58, c++20 not observed), with `p[i] = 0;` added before each lend: one planted claim per function (UNSURE: the two rows of `&p[i + 1]`, and that no `uninitialized` row is left elsewhere)
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

typedef void set_fn(int *x)
    CERASTES_REQUIRES(cerastes_owns(*x))
    CERASTES_ENSURES(cerastes_owns(*x) && *x == 1);

void set1(int *x)
    CERASTES_REQUIRES(cerastes_owns(*x))
    CERASTES_ENSURES(cerastes_owns(*x) && *x == 1)
{
  *x = 1;
}

int fa(set_fn *s, int *a, int m, int n)
    CERASTES_REQUIRES(s != NULL && 0 <= m && m <= 100 && 1 <= n && n <= 100 && (a == NULL || cerastes_owns_range(a, m)))
    CERASTES_ENSURES(r, (a == NULL || cerastes_owns_range(a, m)))
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return -1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i] = 0;
    s(&p[i]);
    CERASTES_CHECK(p[i] == 2);  // <- here
    if (a != NULL && i < m) { a[i] = 2; }
    i++;
  }
  free(p);
  
  return 0;
}

int fb(set_fn *s, int *a, int m, int n)
    CERASTES_REQUIRES(s != NULL && 0 <= m && m <= 100 && 1 <= n && n <= 100 && (a == NULL || cerastes_owns_range(a, m)))
    CERASTES_ENSURES(r, (a == NULL || cerastes_owns_range(a, m)))
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return -1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i] = 0;
    s(&p[i]);
    CERASTES_CHECK(p[i] == 1);
    if (i < m) { a[i] = 2; }  // <- here
    i++;
  }
  free(p);
  
  return 0;
}

int fc(set_fn *s, int *a, int m, int n)
    CERASTES_REQUIRES(s != NULL && 0 <= m && m <= 100 && 1 <= n && n <= 100 && (a == NULL || cerastes_owns_range(a, m)))
    CERASTES_ENSURES(r, (a == NULL || cerastes_owns_range(a, m)))
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return -1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i] = 0;
    s(&p[i]);
    CERASTES_CHECK(p[i] == 1);
    if (a != NULL && i < m) { a[i] = 2; }
    i++;
  }
  free(p);
  s(&p[0]);  // <- here
  return 0;
}

int fd(set_fn *s, int *a, int m, int n)
    CERASTES_REQUIRES(s != NULL && 0 <= m && m <= 100 && 1 <= n && n <= 100 && (a == NULL || cerastes_owns_range(a, m)))
    CERASTES_ENSURES(r, (a == NULL || cerastes_owns_range(a, m)))
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return -1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    s(&p[i + 1]);  // <- here
    
    if (a != NULL && i < m) { a[i] = 2; }
    i++;
  }
  free(p);
  
  return 0;
}

int fe(set_fn *s, int *a, int m, int n)
    CERASTES_REQUIRES(s != NULL && 0 <= m && m <= 100 && 1 <= n && n <= 100 && (a == NULL || cerastes_owns_range(a, m)))
    CERASTES_ENSURES(r, (a == NULL || cerastes_owns_range(a, m)))
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return -1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i] = 0;
    s(&p[i]);
    CERASTES_CHECK(a == NULL || i >= m || a[i] == 2);  // <- here
    if (a != NULL && i < m) { a[i] = 2; }
    i++;
  }
  free(p);
  
  return 0;
}
