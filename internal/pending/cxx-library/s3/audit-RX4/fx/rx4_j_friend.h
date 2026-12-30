#pragma GCC system_header
namespace lib { struct g { template <class T> friend struct same; }; } template <class T> struct lib::same { T a; };
