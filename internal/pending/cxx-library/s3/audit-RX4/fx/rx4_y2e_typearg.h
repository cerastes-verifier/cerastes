#pragma GCC system_header
namespace lib { template <int N> struct buf { char a[N]; }; template <class T> struct tag { int a; }; template <> struct tag<buf<5>> { char a; }; }
