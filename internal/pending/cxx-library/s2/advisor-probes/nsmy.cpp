#include <stdlib.h>
namespace my { extern "C" void abort(void); }
template<int> struct T;
template <class R> char (&pick(R (*)() noexcept))[1];
template <class R> char (&pick(R (*)()))[2];
T<noexcept(my::abort())> t; T<sizeof(pick(&my::abort))> v; T<noexcept(::abort())> t2;
