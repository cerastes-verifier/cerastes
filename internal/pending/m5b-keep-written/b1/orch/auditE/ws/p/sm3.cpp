#include <cerastes.h>
namespace N { struct S { char c; int m; }; }
struct T : N::S { unsigned long f() CERASTES_ENSURES(r, r == 4) { return sizeof(N::S::m) ; } };
unsigned long h() CERASTES_ENSURES(r, r == 4) { enum { K = sizeof(N::S::m) }; return K; }
unsigned long i() CERASTES_ENSURES(r, r == 4) { char b[sizeof(N::S::m)]; return sizeof(b); }
