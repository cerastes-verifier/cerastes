#include <stdlib.h>
extern "C" void abort(void);
template <class R> char (&pick(R (*)() noexcept))[1];
template <class R> char (&pick(R (*)()))[2];
constexpr int k = sizeof(pick(&abort));
template<int> struct S; S<k> s;
S<noexcept(abort())> t;
