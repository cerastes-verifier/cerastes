extern "C" int printf(const char*, ...);
template <int N> struct AA { static constexpr int v = N; enum { e = N + 1 }; };
template <int N> int ff(int q = N) { int a[N + 1]; return q + (int)sizeof(a); }

int f_init(int n) { enum { L = 2 * 8, L2 = L + 1 }; constexpr int x = (L + L2) + 1; return x; }
int f_stat(int n) { enum { L = 2 * 8, L2 = L + 1 }; static constexpr long x = (L + L2) + 1; return (int)x; }
int f_statnc(int n) { enum { L = 2 * 8, L2 = L + 1 }; static int x = (L + L2) + 1; return x; }
int f_agg(int n) { enum { L = 2 * 8, L2 = L + 1 }; constexpr struct Z { int a; long b; } x[2] = {{(L + L2), 1}, {(L + L2) + 1, (L + L2) * 2}}; return x[1].a + (int)x[1].b + x[0].a; }
int f_bound(int n) { enum { L = 2 * 8, L2 = L + 1 }; int a[(L + L2) + 1]; return (int)sizeof(a); }
int f_bound2(int n) { enum { L = 2 * 8, L2 = L + 1 }; int a[(L + L2) + 1][(L + L2)] = {}; return (int)sizeof(a) + a[0][0]; }
int f_castb(int n) { enum { L = 2 * 8, L2 = L + 1 }; return (int)sizeof(((int (*)[(L + L2) + 1])0)[0][0]) + (int)sizeof(char[(L + L2) + 2]); }
int f_casel(int n) { enum { L = 2 * 8, L2 = L + 1 }; switch (n) { case (L + L2) + 1: return 1; case (L + L2) + 1000 ... (L + L2) + 1003: return 2; default: return 3; } }
int f_targ(int n) { enum { L = 2 * 8, L2 = L + 1 }; return AA<(L + L2) + 1>::v + AA<(L + L2)>::e + ff<(L + L2) + 2>(); }
int f_lenumr(int n) { enum { L = 2 * 8, L2 = L + 1 }; enum { Q = (L + L2) + 1, Q2 }; constexpr int y = Q + Q2; return y; }
int f_bitf(int n) { enum { L = 2 * 8, L2 = L + 1 }; struct { int b : (L + L2) + 0 > 30 ? 30 : (L + L2); } z{1}; return z.b; }
int f_align(int n) { enum { L = 2 * 8, L2 = L + 1 }; alignas(((L + L2)) * 0 + 16) int z = 1; return z; }
int f_sassert(int n) { enum { L = 2 * 8, L2 = L + 1 }; static_assert((L + L2) + 1 > 0 && ((L + L2)) != 0, "m"); return 0; }
int f_newb(int n) { enum { L = 2 * 8, L2 = L + 1 }; int *p = new int[(L + L2) + 1]{}; int r = p[(L + L2)]; delete[] p; return r; }
int f_ifc(int n) { enum { L = 2 * 8, L2 = L + 1 }; if constexpr ((L + L2) + 1 > 3) return 1; else return 2; }
int f_noex(int n) { enum { L = 2 * 8, L2 = L + 1 }; return noexcept(n + (L + L2)) + (int)sizeof(int[((L + L2) > 2) + 1]); }
int f_lcls(int n) { enum { L = 2 * 8, L2 = L + 1 }; struct M { static constexpr int m() { return (L + L2) + 1; } int d = (L + L2) + 1; int h(int q = (L + L2) * 2) const { return q; } }; return M::m() + M{}.d + M{}.h(); }
int f_lam(int n) { enum { L = 2 * 8, L2 = L + 1 }; auto l = [](int q) { constexpr int x = (L + L2) + 1; int a[(L + L2) + 2]; return x + (int)sizeof(a) + q; }; return l(n); }
int f_glam(int n) { enum { L = 2 * 8, L2 = L + 1 }; auto l = [](auto q) { constexpr int x = (L + L2) + 1; int a[(L + L2) + 2]; return x + (int)sizeof(a) + (int)q + AA<(L + L2) + 1>::v; }; return l(n) + l(2L); }
int f_lamcap(int n) { enum { L = 2 * 8, L2 = L + 1 }; constexpr int c = (L + L2) + 1; auto l = [=, d = (L + L2) + 2](int q) { return c + d + q; }; return l(n); }
int f_cond(int n) { enum { L = 2 * 8, L2 = L + 1 }; return n ? (L + L2) + 1 : AA<(1 ? (L + L2) : 2)>::v; }
int f_refb(int n) { enum { L = 2 * 8, L2 = L + 1 }; const int& r = (L + L2) + 1; static const int& sr = (L + L2) + 2; return r + sr; }
int f_idx(int n) { enum { L = 2 * 8, L2 = L + 1 }; static constexpr int t[300] = {1, 2, 3}; constexpr int y = t[(L + L2) + 1] + (int)sizeof(char[(L + L2) + 1]); return y; }
int f_chain(int n) { enum { L = 2 * 8, L2 = L + 1 }; constexpr int a = (L + L2) + 1; constexpr int b = a + (L + L2); constexpr int c = b + a + (L + L2); int z[c]; return (int)sizeof(z) + b; }
int f_req(int n) { enum { L = 2 * 8, L2 = L + 1 }; return requires { typename AA<(L + L2) + 1>; AA<(L + L2)>::v; } ? 1 : 0; }
int f_decl(int n) { enum { L = 2 * 8, L2 = L + 1 }; extern int dd(int (*)[(L + L2) + 1], int = (L + L2) + 1); return (int)sizeof(decltype(dd(0))) ; }
int f_typed(int n) { enum { L = 2 * 8, L2 = L + 1 }; typedef char TT[(L + L2) + 1]; using UU = AA<sizeof(TT)>; return UU::v + (int)sizeof(TT); }
int f_stmt(int n) { enum { L = 2 * 8, L2 = L + 1 }; for (int i = (L + L2); i < (L + L2) + 1; ++i) n += i; return n; }
template <class T> int t_init(int n) { enum { L = 2 * 8, L2 = L + 1 }; constexpr int x = (L + L2) + 1; return x; }
template <class T> int t_stat(int n) { enum { L = 2 * 8, L2 = L + 1 }; static constexpr long x = (L + L2) + 1; return (int)x; }
template <class T> int t_statnc(int n) { enum { L = 2 * 8, L2 = L + 1 }; static int x = (L + L2) + 1; return x; }
template <class T> int t_agg(int n) { enum { L = 2 * 8, L2 = L + 1 }; constexpr struct Z { int a; long b; } x[2] = {{(L + L2), 1}, {(L + L2) + 1, (L + L2) * 2}}; return x[1].a + (int)x[1].b + x[0].a; }
template <class T> int t_bound(int n) { enum { L = 2 * 8, L2 = L + 1 }; int a[(L + L2) + 1]; return (int)sizeof(a); }
template <class T> int t_bound2(int n) { enum { L = 2 * 8, L2 = L + 1 }; int a[(L + L2) + 1][(L + L2)] = {}; return (int)sizeof(a) + a[0][0]; }
template <class T> int t_castb(int n) { enum { L = 2 * 8, L2 = L + 1 }; return (int)sizeof(((int (*)[(L + L2) + 1])0)[0][0]) + (int)sizeof(char[(L + L2) + 2]); }
template <class T> int t_casel(int n) { enum { L = 2 * 8, L2 = L + 1 }; switch (n) { case (L + L2) + 1: return 1; case (L + L2) + 1000 ... (L + L2) + 1003: return 2; default: return 3; } }
template <class T> int t_targ(int n) { enum { L = 2 * 8, L2 = L + 1 }; return AA<(L + L2) + 1>::v + AA<(L + L2)>::e + ff<(L + L2) + 2>(); }
template <class T> int t_lenumr(int n) { enum { L = 2 * 8, L2 = L + 1 }; enum { Q = (L + L2) + 1, Q2 }; constexpr int y = Q + Q2; return y; }
template <class T> int t_bitf(int n) { enum { L = 2 * 8, L2 = L + 1 }; struct { int b : (L + L2) + 0 > 30 ? 30 : (L + L2); } z{1}; return z.b; }
template <class T> int t_align(int n) { enum { L = 2 * 8, L2 = L + 1 }; alignas(((L + L2)) * 0 + 16) int z = 1; return z; }
template <class T> int t_sassert(int n) { enum { L = 2 * 8, L2 = L + 1 }; static_assert((L + L2) + 1 > 0 && ((L + L2)) != 0, "m"); return 0; }
template <class T> int t_newb(int n) { enum { L = 2 * 8, L2 = L + 1 }; int *p = new int[(L + L2) + 1]{}; int r = p[(L + L2)]; delete[] p; return r; }
template <class T> int t_ifc(int n) { enum { L = 2 * 8, L2 = L + 1 }; if constexpr ((L + L2) + 1 > 3) return 1; else return 2; }
template <class T> int t_noex(int n) { enum { L = 2 * 8, L2 = L + 1 }; return noexcept(n + (L + L2)) + (int)sizeof(int[((L + L2) > 2) + 1]); }
template <class T> int t_lcls(int n) { enum { L = 2 * 8, L2 = L + 1 }; struct M { static constexpr int m() { return (L + L2) + 1; } int d = (L + L2) + 1; int h(int q = (L + L2) * 2) const { return q; } }; return M::m() + M{}.d + M{}.h(); }
template <class T> int t_lam(int n) { enum { L = 2 * 8, L2 = L + 1 }; auto l = [](int q) { constexpr int x = (L + L2) + 1; int a[(L + L2) + 2]; return x + (int)sizeof(a) + q; }; return l(n); }
template <class T> int t_glam(int n) { enum { L = 2 * 8, L2 = L + 1 }; auto l = [](auto q) { constexpr int x = (L + L2) + 1; int a[(L + L2) + 2]; return x + (int)sizeof(a) + (int)q + AA<(L + L2) + 1>::v; }; return l(n) + l(2L); }
template <class T> int t_lamcap(int n) { enum { L = 2 * 8, L2 = L + 1 }; constexpr int c = (L + L2) + 1; auto l = [=, d = (L + L2) + 2](int q) { return c + d + q; }; return l(n); }
template <class T> int t_cond(int n) { enum { L = 2 * 8, L2 = L + 1 }; return n ? (L + L2) + 1 : AA<(1 ? (L + L2) : 2)>::v; }
template <class T> int t_refb(int n) { enum { L = 2 * 8, L2 = L + 1 }; const int& r = (L + L2) + 1; static const int& sr = (L + L2) + 2; return r + sr; }
template <class T> int t_idx(int n) { enum { L = 2 * 8, L2 = L + 1 }; static constexpr int t[300] = {1, 2, 3}; constexpr int y = t[(L + L2) + 1] + (int)sizeof(char[(L + L2) + 1]); return y; }
template <class T> int t_chain(int n) { enum { L = 2 * 8, L2 = L + 1 }; constexpr int a = (L + L2) + 1; constexpr int b = a + (L + L2); constexpr int c = b + a + (L + L2); int z[c]; return (int)sizeof(z) + b; }
template <class T> int t_req(int n) { enum { L = 2 * 8, L2 = L + 1 }; return requires { typename AA<(L + L2) + 1>; AA<(L + L2)>::v; } ? 1 : 0; }
template <class T> int t_decl(int n) { enum { L = 2 * 8, L2 = L + 1 }; extern int dd(int (*)[(L + L2) + 1], int = (L + L2) + 1); return (int)sizeof(decltype(dd(0))) ; }
template <class T> int t_typed(int n) { enum { L = 2 * 8, L2 = L + 1 }; typedef char TT[(L + L2) + 1]; using UU = AA<sizeof(TT)>; return UU::v + (int)sizeof(TT); }
template <class T> int t_stmt(int n) { enum { L = 2 * 8, L2 = L + 1 }; for (int i = (L + L2); i < (L + L2) + 1; ++i) n += i; return n; }
template <class T> struct C_init { static int m(int n) { enum { L = 2 * 8, L2 = L + 1 }; constexpr int x = (L + L2) + 1; return x; } };
template <class T> struct C_stat { static int m(int n) { enum { L = 2 * 8, L2 = L + 1 }; static constexpr long x = (L + L2) + 1; return (int)x; } };
template <class T> struct C_statnc { static int m(int n) { enum { L = 2 * 8, L2 = L + 1 }; static int x = (L + L2) + 1; return x; } };
template <class T> struct C_agg { static int m(int n) { enum { L = 2 * 8, L2 = L + 1 }; constexpr struct Z { int a; long b; } x[2] = {{(L + L2), 1}, {(L + L2) + 1, (L + L2) * 2}}; return x[1].a + (int)x[1].b + x[0].a; } };
template <class T> struct C_bound { static int m(int n) { enum { L = 2 * 8, L2 = L + 1 }; int a[(L + L2) + 1]; return (int)sizeof(a); } };
template <class T> struct C_bound2 { static int m(int n) { enum { L = 2 * 8, L2 = L + 1 }; int a[(L + L2) + 1][(L + L2)] = {}; return (int)sizeof(a) + a[0][0]; } };
template <class T> struct C_castb { static int m(int n) { enum { L = 2 * 8, L2 = L + 1 }; return (int)sizeof(((int (*)[(L + L2) + 1])0)[0][0]) + (int)sizeof(char[(L + L2) + 2]); } };
template <class T> struct C_casel { static int m(int n) { enum { L = 2 * 8, L2 = L + 1 }; switch (n) { case (L + L2) + 1: return 1; case (L + L2) + 1000 ... (L + L2) + 1003: return 2; default: return 3; } } };
template <class T> struct C_targ { static int m(int n) { enum { L = 2 * 8, L2 = L + 1 }; return AA<(L + L2) + 1>::v + AA<(L + L2)>::e + ff<(L + L2) + 2>(); } };
template <class T> struct C_lenumr { static int m(int n) { enum { L = 2 * 8, L2 = L + 1 }; enum { Q = (L + L2) + 1, Q2 }; constexpr int y = Q + Q2; return y; } };
template <class T> struct C_bitf { static int m(int n) { enum { L = 2 * 8, L2 = L + 1 }; struct { int b : (L + L2) + 0 > 30 ? 30 : (L + L2); } z{1}; return z.b; } };
template <class T> struct C_align { static int m(int n) { enum { L = 2 * 8, L2 = L + 1 }; alignas(((L + L2)) * 0 + 16) int z = 1; return z; } };
template <class T> struct C_sassert { static int m(int n) { enum { L = 2 * 8, L2 = L + 1 }; static_assert((L + L2) + 1 > 0 && ((L + L2)) != 0, "m"); return 0; } };
template <class T> struct C_newb { static int m(int n) { enum { L = 2 * 8, L2 = L + 1 }; int *p = new int[(L + L2) + 1]{}; int r = p[(L + L2)]; delete[] p; return r; } };
template <class T> struct C_ifc { static int m(int n) { enum { L = 2 * 8, L2 = L + 1 }; if constexpr ((L + L2) + 1 > 3) return 1; else return 2; } };
template <class T> struct C_noex { static int m(int n) { enum { L = 2 * 8, L2 = L + 1 }; return noexcept(n + (L + L2)) + (int)sizeof(int[((L + L2) > 2) + 1]); } };
template <class T> struct C_lcls { static int m(int n) { enum { L = 2 * 8, L2 = L + 1 }; struct M { static constexpr int m() { return (L + L2) + 1; } int d = (L + L2) + 1; int h(int q = (L + L2) * 2) const { return q; } }; return M::m() + M{}.d + M{}.h(); } };
template <class T> struct C_lam { static int m(int n) { enum { L = 2 * 8, L2 = L + 1 }; auto l = [](int q) { constexpr int x = (L + L2) + 1; int a[(L + L2) + 2]; return x + (int)sizeof(a) + q; }; return l(n); } };
template <class T> struct C_glam { static int m(int n) { enum { L = 2 * 8, L2 = L + 1 }; auto l = [](auto q) { constexpr int x = (L + L2) + 1; int a[(L + L2) + 2]; return x + (int)sizeof(a) + (int)q + AA<(L + L2) + 1>::v; }; return l(n) + l(2L); } };
template <class T> struct C_lamcap { static int m(int n) { enum { L = 2 * 8, L2 = L + 1 }; constexpr int c = (L + L2) + 1; auto l = [=, d = (L + L2) + 2](int q) { return c + d + q; }; return l(n); } };
template <class T> struct C_cond { static int m(int n) { enum { L = 2 * 8, L2 = L + 1 }; return n ? (L + L2) + 1 : AA<(1 ? (L + L2) : 2)>::v; } };
template <class T> struct C_refb { static int m(int n) { enum { L = 2 * 8, L2 = L + 1 }; const int& r = (L + L2) + 1; static const int& sr = (L + L2) + 2; return r + sr; } };
template <class T> struct C_idx { static int m(int n) { enum { L = 2 * 8, L2 = L + 1 }; static constexpr int t[300] = {1, 2, 3}; constexpr int y = t[(L + L2) + 1] + (int)sizeof(char[(L + L2) + 1]); return y; } };
template <class T> struct C_chain { static int m(int n) { enum { L = 2 * 8, L2 = L + 1 }; constexpr int a = (L + L2) + 1; constexpr int b = a + (L + L2); constexpr int c = b + a + (L + L2); int z[c]; return (int)sizeof(z) + b; } };
template <class T> struct C_req { static int m(int n) { enum { L = 2 * 8, L2 = L + 1 }; return requires { typename AA<(L + L2) + 1>; AA<(L + L2)>::v; } ? 1 : 0; } };
template <class T> struct C_typed { static int m(int n) { enum { L = 2 * 8, L2 = L + 1 }; typedef char TT[(L + L2) + 1]; using UU = AA<sizeof(TT)>; return UU::v + (int)sizeof(TT); } };
template <class T> struct C_stmt { static int m(int n) { enum { L = 2 * 8, L2 = L + 1 }; for (int i = (L + L2); i < (L + L2) + 1; ++i) n += i; return n; } };
int main() {
  printf("f_init %d\n", f_init(3));
  printf("f_stat %d\n", f_stat(3));
  printf("f_statnc %d\n", f_statnc(3));
  printf("f_agg %d\n", f_agg(3));
  printf("f_bound %d\n", f_bound(3));
  printf("f_bound2 %d\n", f_bound2(3));
  printf("f_castb %d\n", f_castb(3));
  printf("f_casel %d\n", f_casel(3));
  printf("f_targ %d\n", f_targ(3));
  printf("f_lenumr %d\n", f_lenumr(3));
  printf("f_bitf %d\n", f_bitf(3));
  printf("f_align %d\n", f_align(3));
  printf("f_sassert %d\n", f_sassert(3));
  printf("f_newb %d\n", f_newb(3));
  printf("f_ifc %d\n", f_ifc(3));
  printf("f_noex %d\n", f_noex(3));
  printf("f_lcls %d\n", f_lcls(3));
  printf("f_lam %d\n", f_lam(3));
  printf("f_glam %d\n", f_glam(3));
  printf("f_lamcap %d\n", f_lamcap(3));
  printf("f_cond %d\n", f_cond(3));
  printf("f_refb %d\n", f_refb(3));
  printf("f_idx %d\n", f_idx(3));
  printf("f_chain %d\n", f_chain(3));
  printf("f_req %d\n", f_req(3));
  printf("f_decl %d\n", f_decl(3));
  printf("f_typed %d\n", f_typed(3));
  printf("f_stmt %d\n", f_stmt(3));
  printf("t_init<int> %d\n", t_init<int>(3));
  printf("t_stat<int> %d\n", t_stat<int>(3));
  printf("t_statnc<int> %d\n", t_statnc<int>(3));
  printf("t_agg<int> %d\n", t_agg<int>(3));
  printf("t_bound<int> %d\n", t_bound<int>(3));
  printf("t_bound2<int> %d\n", t_bound2<int>(3));
  printf("t_castb<int> %d\n", t_castb<int>(3));
  printf("t_casel<int> %d\n", t_casel<int>(3));
  printf("t_targ<int> %d\n", t_targ<int>(3));
  printf("t_lenumr<int> %d\n", t_lenumr<int>(3));
  printf("t_bitf<int> %d\n", t_bitf<int>(3));
  printf("t_align<int> %d\n", t_align<int>(3));
  printf("t_sassert<int> %d\n", t_sassert<int>(3));
  printf("t_newb<int> %d\n", t_newb<int>(3));
  printf("t_ifc<int> %d\n", t_ifc<int>(3));
  printf("t_noex<int> %d\n", t_noex<int>(3));
  printf("t_lcls<int> %d\n", t_lcls<int>(3));
  printf("t_lam<int> %d\n", t_lam<int>(3));
  printf("t_glam<int> %d\n", t_glam<int>(3));
  printf("t_lamcap<int> %d\n", t_lamcap<int>(3));
  printf("t_cond<int> %d\n", t_cond<int>(3));
  printf("t_refb<int> %d\n", t_refb<int>(3));
  printf("t_idx<int> %d\n", t_idx<int>(3));
  printf("t_chain<int> %d\n", t_chain<int>(3));
  printf("t_req<int> %d\n", t_req<int>(3));
  printf("t_decl<int> %d\n", t_decl<int>(3));
  printf("t_typed<int> %d\n", t_typed<int>(3));
  printf("t_stmt<int> %d\n", t_stmt<int>(3));
  printf("C_init<int>::m %d\n", C_init<int>::m(3));
  printf("C_stat<int>::m %d\n", C_stat<int>::m(3));
  printf("C_statnc<int>::m %d\n", C_statnc<int>::m(3));
  printf("C_agg<int>::m %d\n", C_agg<int>::m(3));
  printf("C_bound<int>::m %d\n", C_bound<int>::m(3));
  printf("C_bound2<int>::m %d\n", C_bound2<int>::m(3));
  printf("C_castb<int>::m %d\n", C_castb<int>::m(3));
  printf("C_casel<int>::m %d\n", C_casel<int>::m(3));
  printf("C_targ<int>::m %d\n", C_targ<int>::m(3));
  printf("C_lenumr<int>::m %d\n", C_lenumr<int>::m(3));
  printf("C_bitf<int>::m %d\n", C_bitf<int>::m(3));
  printf("C_align<int>::m %d\n", C_align<int>::m(3));
  printf("C_sassert<int>::m %d\n", C_sassert<int>::m(3));
  printf("C_newb<int>::m %d\n", C_newb<int>::m(3));
  printf("C_ifc<int>::m %d\n", C_ifc<int>::m(3));
  printf("C_noex<int>::m %d\n", C_noex<int>::m(3));
  printf("C_lcls<int>::m %d\n", C_lcls<int>::m(3));
  printf("C_lam<int>::m %d\n", C_lam<int>::m(3));
  printf("C_glam<int>::m %d\n", C_glam<int>::m(3));
  printf("C_lamcap<int>::m %d\n", C_lamcap<int>::m(3));
  printf("C_cond<int>::m %d\n", C_cond<int>::m(3));
  printf("C_refb<int>::m %d\n", C_refb<int>::m(3));
  printf("C_idx<int>::m %d\n", C_idx<int>::m(3));
  printf("C_chain<int>::m %d\n", C_chain<int>::m(3));
  printf("C_req<int>::m %d\n", C_req<int>::m(3));
  printf("C_typed<int>::m %d\n", C_typed<int>::m(3));
  printf("C_stmt<int>::m %d\n", C_stmt<int>::m(3));
}
