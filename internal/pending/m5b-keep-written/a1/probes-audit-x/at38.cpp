typedef void F(void);
void p(__attribute__((noreturn)) F *cb, F *other);
int r(F *a) { a(); }
int s(__attribute__((noreturn)) F *a) { a(); }
F q; int t() { q(); }
template <class T> void u(__attribute__((noreturn)) T x); void v(F *f) { u(f); }
__attribute__((noreturn)) auto l = [](int) {};
struct S { __attribute__((noreturn)) void (*m)(void); __attribute__((noreturn)) void n(); __attribute__((noreturn)) F fm; }; void (S::*pm __attribute__((noreturn)))(void);
void w() { __attribute__((noreturn)) F bf; __attribute__((noreturn)) int z = 0;  try { } catch (__attribute__((noreturn)) int c) { } }
