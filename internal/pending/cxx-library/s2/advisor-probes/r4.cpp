#include <cerastes.h>
extern "C" int abs(int);
enum { K = noexcept(abs(1)) };
int f() CERASTES_ENSURES(r, r == 0) { return K; }
