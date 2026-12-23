// A concept whose definition has a lambda that names a parameter of the
// requires-expression is folded to false (no attribute involved).
template<class U> concept KL = requires(U a) { requires [] { return sizeof(decltype(a)) > 0; }(); };
static_assert(KL<int>);
