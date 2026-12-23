#include <cerastes.h>
#define ID(...) __VA_ARGS__
typedef int T;
#define T(...) int z = 5, *
/* parameter: T [[..]] (x) */
int k(ID(T CERASTES_MUST_INIT (x))) CERASTES_ENSURES(r, r == 0) { return 0; }
