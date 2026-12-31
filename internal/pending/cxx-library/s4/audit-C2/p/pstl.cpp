#include <vector>
#include <cerastes.h>
#ifdef _PSTL_PAR_BACKEND_TBB
#define FOUND 1
#else
#define FOUND 0
#endif
int main() CERASTES_ENSURES(r, r == 0) { return FOUND; }
