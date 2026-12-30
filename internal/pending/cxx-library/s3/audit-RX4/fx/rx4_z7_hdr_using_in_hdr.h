#pragma GCC system_header
extern "C" int abs(int); namespace lib { enum class E { circ = 1 + noexcept(abs(0)) }; template <int N> struct buf { char a[N]; }; template <class T> struct tag { char a; }; template <> struct tag<buf<1>> { int a; }; } namespace q { using lib::E::circ; }
