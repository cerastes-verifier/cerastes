// A local class with a default member initializer in a lambda that is rescanned
// for a template instance (no attribute): the initializer is lost.
template<class T> auto f(T) -> decltype([] { struct L { bool b = true; }; static_assert(L().b); return 1; }());
int u() { return f(1); }
