template<class F> constexpr bool g(F) { return true; }
template<class T> struct S { [[edg::r_pre(g([](decltype(T::nope)) {}))]] void a(), b(); };
int u() { S<int> s; s.a(); s.b(); return 0; }
