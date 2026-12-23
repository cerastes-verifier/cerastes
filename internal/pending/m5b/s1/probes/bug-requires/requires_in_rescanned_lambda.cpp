// A requires-expression in a lambda that is rescanned for a template instance.
template<bool B> struct X { static constexpr bool value = B; };
#if TEST_NUMBER == 1
// lambda in a trailing return type
template<class T> auto f(T) -> decltype([]{ return X<requires(T t) { t.nope(); }>{}; }()) { return {}; }
#elif TEST_NUMBER == 2
// lambda in a default template argument
template<class T, class R = decltype([]{ return X<requires(T t) { t.nope(); }>{}; }())> R f(T) { return {}; }
#elif TEST_NUMBER == 3
// a requires-expression with no parameters (type requirement)
template<class T> auto f(T) -> decltype([]{ return X<requires { typename T::nope; }>{}; }()) { return {}; }
#elif TEST_NUMBER == 4
// the same as 1 through static_assert
template<class T> auto f(T) -> decltype([]{ static_assert(!requires(T t) { t.nope(); }); return X<false>{}; }()) { return {}; }
#endif
static_assert(!decltype(f(1))::value, "int has no nope(): the requires-expression is false");
