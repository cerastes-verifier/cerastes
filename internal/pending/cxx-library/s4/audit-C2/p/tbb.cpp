#include <vector>
#include <cerastes.h>
#if _GLIBCXX_USE_TBB_PAR_BACKEND
#define FOUND 1
#else
#define FOUND 0
#endif
int main() CERASTES_ENSURES(r, r == 0) { return FOUND; }
