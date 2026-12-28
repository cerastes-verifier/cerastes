typedef void F(void);
void p([[gnu::noreturn]] F *cb, F *other);
int r(F *a) { a(); }
int s([[gnu::noreturn]] F *a) { a(); }
F q; int t() { q(); }
template <class T> void u([[gnu::noreturn]] T x); void v(F *f) { u(f); }
[[gnu::noreturn]] auto l = [](int) {};
auto l2 = [] [[gnu::noreturn]] () { for (;;) ; };
struct S { [[gnu::noreturn]] void (*m)(void); [[gnu::noreturn]] void n(); [[gnu::noreturn]] F fm; }; void (S::*pm [[gnu::noreturn]])(void);
enum [[gnu::noreturn]] En { e1 [[gnu::noreturn]] };
void w() { [[gnu::noreturn]] F bf; [[gnu::noreturn]] int z = 0; for ([[gnu::noreturn]] int i : {1, 2}) { } try { } catch ([[gnu::noreturn]] int c) { } }
