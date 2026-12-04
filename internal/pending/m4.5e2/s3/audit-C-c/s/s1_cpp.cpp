// audit C-c C: the C++ attribute spellings ([[cerastes::requires]], cerastes::owns_range, cerastes::owns(p[i])) for the forms of items 8 to 10. W-marked lines must fail
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int* a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int first(const int* a, int n) [[cerastes::requires(cerastes::reads_range(a, n) && 1 <= n)]] { return a[0]; }
int get(const int* p, int n) [[cerastes::requires(cerastes::reads_range(p + 1, n) && 1 <= n)]] [[cerastes::ensures(r, cerastes::reads_range(p + 1, n) && r == p[1])]] { (void)n; return p[1]; }
int get_w(const int* p, int n) [[cerastes::requires(cerastes::reads_range(p + 1, n) && 1 <= n)]] [[cerastes::ensures(r, cerastes::reads_range(p + 1, n))]] { (void)n; return p[0]; /*W*/ }
void set(int* p, int i) [[cerastes::requires(cerastes::owns(p[i]) && 0 <= i)]] [[cerastes::ensures(cerastes::owns(p[i]) && p[i] == 7)]] { p[i] = 7; }
void set_w(int* p, int i) [[cerastes::requires(cerastes::owns(p[i]) && 0 <= i)]] [[cerastes::ensures(cerastes::owns(p[i]))]] { p[i + 1] = 7; /*W*/ }
void setd(int* p, int i) [[cerastes::requires(cerastes::owns(*(p + i)) && 0 <= i)]] [[cerastes::ensures(cerastes::owns(*(p + i)) && *(p + i) == cerastes::old(*(p + i)))]] { (void)p; (void)i; }
int addr(int* p, int n) [[cerastes::requires(cerastes::owns_range(&p[2], n) && 1 <= n)]] [[cerastes::ensures(r, cerastes::owns_range(&p[2], n) && p[2] == 1)]] { (void)n; p[2] = 1; return 0; }
int addr_w(int* p, int n) [[cerastes::requires(cerastes::owns_range(&p[2], n) && 1 <= n)]] [[cerastes::ensures(r, cerastes::owns_range(&p[2], n))]] { (void)n; p[1] = 1; /*W*/
  return 0; }
int q(const int* p, int n) [[cerastes::requires(cerastes::reads_range(p, n) && 2 <= n && cerastes_forall(nonneg, p + 1, n - 1) && first(p + 1, n - 1) >= 0)]] [[cerastes::ensures(r, cerastes::reads_range(p, n) && r >= 0)]] { (void)n; return p[1]; }
int q_w(const int* p, int n) [[cerastes::requires(cerastes::reads_range(p, n) && 2 <= n && cerastes_forall(nonneg, &p[1], n - 1))]] [[cerastes::ensures(r, cerastes::reads_range(p, n) && r >= 0)]] { (void)n; return p[0]; /*W*/ }
int use() { int a[4] = {1, 2, 3, 4}; int r = get(a, 3); [[cerastes::check(r == 2)]]; set(a, 3); [[cerastes::check(a[3] == 7 && a[2] == 3)]]; return r; }
int use_w() { int a[3] = {1, 2, 3}; return get(a, 3); /*W*/ }
int use_q() { int a[3] = {-1, 2, 3}; return q(a, 3); }
int use_q_w() { int a[3] = {1, 2, -3}; return q(a, 3); /*W*/ }
int use_chk() { int a[4] = {-1, 2, 3, 4}; [[cerastes::check(cerastes_forall(nonneg, a + 1, 3) && first(&a[1], 3) == 2)]]; return a[0]; }
int use_chk_w() { int a[4] = {1, 2, 3, -4}; [[cerastes::check(cerastes_forall(nonneg, a + 1, 3))]]; /*W*/
  return a[0]; }
