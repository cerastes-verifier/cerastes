#pragma GCC system_header
namespace zz { template <class T> struct same { T a; }; } namespace lib { template <class T> using same = zz::same<T>; }
