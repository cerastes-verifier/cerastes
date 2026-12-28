extern "C" void abort(void);
#include <stdlib.h>
template<int> struct S; 
template <class R> char (&pick(R (*)() noexcept))[1];
template <class R> char (&pick(R (*)()))[2];
S<noexcept(abort())> t; S<sizeof(pick(&abort))> v;
