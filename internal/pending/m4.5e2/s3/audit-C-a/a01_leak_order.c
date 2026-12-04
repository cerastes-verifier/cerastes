// audit C-a item 3: code orderings of pointers into two objects must report pointer-comparison at each marked line
#include <cerastes.h>
#include <assert.h>

int takes(int v) { return v; }

int f_if_after_check(void) {
  int a[2] = {0, 0}; int b[2] = {0, 0}; int *p = a; int *q = b;
  CERASTES_CHECK(!(p < q));
  if (p < q) { return 1; }  // L10 expect pointer-comparison
  return a[0] + b[0];
}
int f_return(void) {
  int a[2] = {0, 0}; int b[2] = {0, 0}; int *p = a; int *q = b;
  CERASTES_CHECK(!(p < q));
  return p < q;  // L16
}
int f_arg(void) {
  int a[2] = {0, 0}; int b[2] = {0, 0}; int *p = a; int *q = b;
  CERASTES_CHECK(!(p < q));
  return takes(p < q);  // L21
}
int f_cond(void) {
  int a[2] = {0, 0}; int b[2] = {0, 0}; int *p = a; int *q = b;
  CERASTES_CHECK(!(p < q));
  return p < q ? 1 : 2;  // L26
}
int f_init(void) {
  int a[2] = {0, 0}; int b[2] = {0, 0}; int *p = a; int *q = b;
  CERASTES_CHECK(!(p < q));
  int x = p < q;  // L31
  return x;
}
int f_assign(void) {
  int a[2] = {0, 0}; int b[2] = {0, 0}; int *p = a; int *q = b; int x = 0;
  CERASTES_CHECK(!(p < q));
  x = p >= q;  // L37
  return x;
}
int f_and(int c) {
  int a[2] = {0, 0}; int b[2] = {0, 0}; int *p = a; int *q = b;
  CERASTES_CHECK(!(p < q));
  if (c > 0 && p <= q) { return 1; }  // L43
  return 0;
}
int f_while_inv(int n) CERASTES_REQUIRES(0 <= n) {
  int a[2] = {0, 0}; int b[2] = {0, 0}; int *p = a; int *q = b; int i = 0;
  CERASTES_INVARIANT(0 <= i && !(p < q))
  CERASTES_DECREASES(n - i)
  while (i < n && p < q) { i++; }  // L50
  return 0;
}
int f_while_body(int n) CERASTES_REQUIRES(0 <= n) {
  int a[2] = {0, 0}; int b[2] = {0, 0}; int *p = a; int *q = b; int i = 0; int x = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && !(p < q) && !(q < p))
  CERASTES_DECREASES(n - i)
  while (i < n) { x = p < q; i++; }  // L57
  return x;
}
int f_for(int n) CERASTES_REQUIRES(0 <= n) {
  int a[2] = {0, 0}; int b[2] = {0, 0}; int *p = a; int *q = b; int i;
  CERASTES_INVARIANT(0 <= i && !(p < q))
  CERASTES_DECREASES(n - i)
  for (i = 0; i < n && !(p < q); i++) { }  // L64
  return 0;
}
int f_do(int n) CERASTES_REQUIRES(0 <= n) {
  int a[2] = {0, 0}; int b[2] = {0, 0}; int *p = a; int *q = b; int i = 0;
  CERASTES_INVARIANT(0 <= i && !(p < q))
  CERASTES_DECREASES(n - i)
  do { i++; } while (i < n && p > q);  // L71
  return 0;
}
int f_assert(void) {
  int a[2] = {0, 0}; int b[2] = {0, 0}; int *p = a; int *q = b;
  CERASTES_CHECK(!(p < q));
  assert(!(p < q));  // L77 code: pointer-comparison
  return 0;
}
int f_store(void) {
  int a[2] = {0, 0}; int b[2] = {0, 0}; int *p = a; int *q = b; int x = 0; int *r = &x;
  CERASTES_CHECK(!(p < q));
  *r = p < q;  // L83
  return x;
}





int f_switch(void) {
  int a[2] = {0, 0}; int b[2] = {0, 0}; int *p = a; int *q = b;
  CERASTES_CHECK(!(p < q));
  switch (p < q) { case 0: return 0; default: return 1; }  // L94
}
int f_compound(void) {
  int a[2] = {0, 0}; int b[2] = {0, 0}; int *p = a; int *q = b; int x = 0;
  CERASTES_CHECK(!(p < q));
  x += p < q;  // L99
  return x;
}
