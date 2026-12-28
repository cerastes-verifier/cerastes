//type:fp
//options_all:--c++23 --il_display
//remark:[GH #?] A written constant expression that names a file-scope constant is kept
//match_regex:expr:\s+func-scope expr-node@\w+(\s+\w+:\s+TRUE)*\s+kind:\s+ck_integer\s+integer_value:\s+17\b
//match_regex:expr:\s+func-scope expr-node@\w+(\s+\w+:\s+TRUE)*\s+kind:\s+ck_integer\s+integer_value:\s+22\b
//match_regex:constant-expr referrer:\s+file-scope constant@\w+: 3(UL)?\s
//match_regex:expr:\s+func-scope expr-node@\w+(\s+\w+:\s+TRUE)*\s+kind:\s+ck_integer\s+integer_value:\s+40\b
//match_regex:constant-expr referrer:\s+file-scope constant@\w+: 50(UL)?\s
//match_regex:expr:\s+func-scope expr-node@\w+(\s+\w+:\s+TRUE)*\s+kind:\s+ck_integer\s+integer_value:\s+62\b
//match_regex:expr:\s+func-scope expr-node@\w+(\s+\w+:\s+TRUE)*\s+kind:\s+ck_integer\s+integer_value:\s+404\b
//match_regex:constant@\w+\n(?:[^\n]+\n)*?\s*unmangled_name_or_mangled_encoding:[^\n]*(?:\n[^\n]*)?"Untouched"\n(?:[^\n]+\n)*?integer_value:\s+24\n
//match_regex:\A(?![\s\S]*?constant@\w+\n(?:[^\n]+\n)*?\s*unmangled_name_or_mangled_encoding:[^\n]*(?:\n[^\n]*)?"Untouched"\n(?:[^\n]+\n)*?expr:)
// 12/26/26  [GH #?]
// The expression behind a computed constant was discarded when the tree named
// a file-scope constant that records its own expression: an enumerator that
// has an expression, or a default argument that is converted.  Each function
// below names one, and the IL listing shows the expression that was written
// (the values 17, 22, 3, 40, 50, 62 and 404 pick out the constants; a bound
// is recorded as a reference of the function's scope).  A tree that is mixed
// for another reason is treated as before: the enumerator "Untouched" names a
// static local, and no expression is recorded for it.
struct S {
  constexpr unsigned long find(char c, unsigned long pos = 0) const {
    return pos + (c == 'a' ? 1 : 2);
  }
};

template <class C> struct V {
  typedef decltype(sizeof(0)) size_type;
  const C *p;
  constexpr V(const C *s) noexcept : p(s) {}
  constexpr size_type find(C c, size_type pos = 0) const noexcept;
};
template <class C> constexpr typename V<C>::size_type
V<C>::find(C c, size_type pos) const noexcept {
  if consteval { return p[pos] == c ? pos : (size_type)-1; }
  return pos;
}

enum { W = 2 * 8 };

int enumerator() {
  constexpr int x = W + 1;                                    // 17
  return 0;
}

int initializer() {
  constexpr int x = 20 + (int)sizeof(char[2 + (int)S{}.find('c') * 0]) +
                    0 * (int)sizeof(S{}.find('a'));           // 22
  return 0;
}

int cast_bound(int n) {
  (void)sizeof(((int (*)[3 + (int)S{}.find('a') * 0])0)[0][0]);
  return n;
}

int case_label(int n) {
  switch (n) {
    case 40 + (int)V<char>("abc").find('a'):
      return 1;
    default:
      return 0;
  }
}

int array_bound() {
  int a[50 + (int)V<char>("abc").find('a')] = {};
  return a[0];
}

int local_variable() {
  constexpr int k = 60;
  constexpr int x = k + (int)sizeof(char[2 + (int)S{}.find('c') * 0]) +
                    0 * (int)sizeof(S{}.find('a'));           // 62
  return 0;
}

template <const int &R> struct B { enum { e = R + 1 }; };

int template_argument_naming_a_static_local() {
  static constexpr int s = 3;
  constexpr int y = B<s>::e + 400;                             // 404
  return 0;
}

int mixed_otherwise() {
  static constexpr int s = 3;
  enum { Untouched = s * 8 };                                  // 24
  constexpr int x = Untouched + 500;
  return 0;
}
