#include <vector>
#include <cerastes.h>
#if __has_include(<only_there.h>)
#define FOUND 1
#else
#define FOUND 0
#endif
int main() CERASTES_ENSURES(r, r == 0) { return FOUND; }
