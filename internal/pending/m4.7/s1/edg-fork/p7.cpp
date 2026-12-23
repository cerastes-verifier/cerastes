typedef int F(int x) [[edg::r_tpre(x > 0)]];
typedef int G(int x) [[edg::r_tpre(x > 5)]];
template<class T> struct id { typedef T type; };
template<class T> T make(T t) { return t; }
F *a; G *g; int (*h)(int);
void use(F *const cq, F &r, int c, const volatile F *vq) {
  decltype(a) x1; int *b1 = x1;
  __typeof__(*a) *x2; int *b2 = x2;
  auto x3 = a; int *b3 = x3;
  auto x4 = cq; int *b4 = x4;
  auto *x5 = &r; int *b5 = x5;
  id<F>::type *x6; int *b6 = x6;
  int *b7 = make(a);
  int *b8 = c ? a : a;
  int *b9 = c ? a : g;
  int *b10 = c ? a : h;
  int *b11 = c ? h : a;
  F *ar[] = { a, g }; int *b12 = ar[1];
  int *b13 = (F *)h;
  int *b14 = &*a;
  auto x15 = +a; int *b15 = x15;
}
extern F *e1; extern G *e1; int *b16 = e1;
extern G *e2; extern F *e2; int *b17 = e2;
F *ret(); int (*ret())(int); int *b18 = ret();
F fdecl; int fdecl(int x) { return x; } int *b19 = fdecl;
struct S { F m; }; int *b20 = &S::m;
void prm(F *p); void prm(G *p); void prm(G *p) { int *b21 = p; }
