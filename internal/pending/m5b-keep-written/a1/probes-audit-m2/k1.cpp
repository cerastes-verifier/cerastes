//type:cppbe
//options:--c++20 --clang_version=210108
//remark:[GH #?] A written expression whose value is an enumerator is kept
//match_regex:^  int f_generic\(int n\) \{ return n \+ \(_Generic\(n, int: B, default: A\)\); \} $
//match_regex:^  int f_nested\(int n\) \{ return n \+ \(_Generic\(n, int: _Generic\(n, int: B, default: A\), default: A\)\); \} $
//match_regex:^  int f_extension\(int n\) \{ return n \+ \(__extension__ B\); \} $
//match_regex:^  int f_plus\(int n\) \{ return n \+ \+\(B\); \} $
//match_regex:^  int f_comma\(int n\) \{ return n \+ \(\(0, B\)\); \} $
//match_regex:^  int f_parens\(int n\) \{ return n \+ \(\(B\)\); \} $
//match_regex:^  void bounds\(\) \{ int a1\[_Generic\(0, int: B, default: A\)\]; int a2\[\+\(B\)\]; int a3\[__extension__ B\]; int a4\[\(0, B\)\]; \} $
//match_regex:^  struct S \{ unsigned b1: _Generic\(0, int: B, default: A\); unsigned b2: \+\(B\); unsigned b3: __extension__ B; \}; $
//match_regex:^  int ar\[_Generic\(0, int: B, default: A\)\]; $
//
// The front end shares the use of an enumerator with its definition, and took
// the definition also where a construct had put an expression behind the use:
// the generated C++ had the enumerator alone, without the _Generic and its
// controlling expression, the __extension__, the unary plus, or the left
// operand of the comma.
// 12/27/26  [GH #?]

enum E { A = 1, B = 2 };
int f_generic(int n) { return n + _Generic(n, int: B, default: A); }
int f_nested(int n) { return n + _Generic(n, int: _Generic(n, int: B, default: A), default: A); }
int f_extension(int n) { return n + __extension__ B; }
int f_plus(int n) { return n + +B; }
int f_comma(int n) { return n + (0, B); }
int f_parens(int n) { return n + (B); }
void bounds() { int a1[_Generic(0, int: B, default: A)]; int a2[+B]; int a3[__extension__ B]; int a4[(0, B)]; }
struct S { unsigned b1 : _Generic(0, int: B, default: A); unsigned b2 : +B; unsigned b3 : __extension__ B; };
int ar[_Generic(0, int: B, default: A)];
