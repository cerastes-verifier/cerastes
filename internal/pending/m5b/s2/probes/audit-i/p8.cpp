// must-match between an instance and an explicit specialization, and redeclarations
template <class T> void f(T x) [[edg::r_pre(x)]];
template <> void f<int>(int x) [[edg::r_pre(x)]];
template <> void f<int>(int x) [[edg::r_pre(x)]] {}
template <class T> struct S { void m(T x) [[edg::r_pre(x)]]; };
template <class T> void S<T>::m(T x) [[edg::r_pre(x)]] {}
template <> void S<double>::m(double x) [[edg::r_pre(x)]] {}
void g() { f(1); f(1.5); S<int> s; s.m(1); S<double> d; d.m(1.0); }
