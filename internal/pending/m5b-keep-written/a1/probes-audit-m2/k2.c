//type:cppbe
//options:--c23 --clang_version=210108
//remark:[GH #?] A written expression whose value is an enumerator is kept (C)
//match_regex:^  int f_generic\(int n\) \{ return n \+ \(_Generic\(n, int: B, default: A\)\); \} $
//match_regex:^  int f_choose\(int n\) \{ return n \+ \(__builtin_choose_expr\(1, B, A\)\); \} $
//match_regex:^  int f_extension\(int n\) \{ return n \+ \(__extension__ B\); \} $
//match_regex:^  int f_plus\(int n\) \{ return n \+ \+B; \} $
//match_regex:^  int f_subscript\(int \*p\) \{ return p\[_Generic\(\*p, int: B, default: A\)\] \+ p\[\+B\]; \} $
//match_regex:^  int f_argument\(int n\) \{ return g\(__extension__ B\) \+ g\(\+B\); \} $
//match_regex:^  void bounds\(void\) \{ int a1\[_Generic\(0, int: B, default: A\)\]; int a2\[\+B\]; int a3\[__extension__ B\]; int a4\[\(0, B\)\]; \} $
//match_regex:return sizeof\(int \[_Generic\(0, int: B, default: A\)\]\); \} $
//match_regex:^  struct S \{ unsigned b1: _Generic\(0, int: B, default: A\); unsigned b2: \+B; unsigned b3: __extension__ B; \}; $
//match_regex:^  typedef int T\[__extension__ B\]; $
//
// See GH-enumerator-kept-expression.
// 12/27/26  [GH #?]

enum E { A = 1, B = 2 };
int g(int);
int f_generic(int n) { return n + _Generic(n, int: B, default: A); }
int f_choose(int n) { return n + __builtin_choose_expr(1, B, A); }
int f_extension(int n) { return n + __extension__ B; }
int f_plus(int n) { return n + +B; }
int f_subscript(int *p) { return p[_Generic(*p, int: B, default: A)] + p[+B]; }
int f_argument(int n) { return g(__extension__ B) + g(+B); }
void bounds(void) { int a1[_Generic(0, int: B, default: A)]; int a2[+B]; int a3[__extension__ B]; int a4[(0, B)]; }
int fsize(void) { return sizeof(int[_Generic(0, int: B, default: A)]); }
struct S { unsigned b1 : _Generic(0, int: B, default: A); unsigned b2 : +B; unsigned b3 : __extension__ B; };
typedef int T[__extension__ B];
