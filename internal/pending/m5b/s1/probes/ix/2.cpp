template<class F> constexpr bool g(F) { return true; }
template<class T> struct S { [[edg::r_pre([](T t) { return sizeof(t) == sizeof(T); }(T{}))]] void a(), b(); };
template<class T> void S<T>::b() {}
template<class T> void S<T>::a() {}
int u() { S<int> s; s.a(); s.b(); return 0; }
