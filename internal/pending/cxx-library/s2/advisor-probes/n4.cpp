#include <stdio.h>
extern "C" int puts(const char*) noexcept;
template<int> struct S; 
template <class R> char (&pick(R (*)(const char*) noexcept))[1];
template <class R> char (&pick(R (*)(const char*)))[2];
S<noexcept(puts(""))> t; S<sizeof(pick(&puts))> v;
