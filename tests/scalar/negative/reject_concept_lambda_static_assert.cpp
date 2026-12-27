// expect: rejected terse_static_assert @ L9
// mode: c++20
// twin: tests/scalar/static_assert_skipped.cpp
// Pins: Audit R's re-read item 2: the front end's wrong fold of the concept shows as a failed assertion that clang and g++ accept: fail closed. A fix of the fold in the fork changes this test
#include <cerastes.h>

template <class U> concept KL = requires(U a) { requires [] { return sizeof(decltype(a)) > 0; }(); };

static_assert(KL<int>);  // <- here
