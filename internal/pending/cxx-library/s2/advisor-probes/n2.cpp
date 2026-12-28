extern "C" void abort(void);
extern "C" int abs(int);
extern "C" int foo(int);
template<int> struct S; 
S<noexcept(abort())> t; S<noexcept(abs(1))> u; S<noexcept(foo(1))> u2;
template <class R> char (&pick(R (*)(int) noexcept))[1];
template <class R> char (&pick(R (*)(int)))[2];
S<sizeof(pick(&abs))> v;
