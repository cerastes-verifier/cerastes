#include <cerastes.h>
#define F(...) , 2
#define SECOND(a, b, ...) b
#define X(...) SECOND(__VA_ARGS__, 1, 1)
#define PROBE(...) X(F __VA_ARGS__ ())
int h(void) CERASTES_ENSURES(r, r == 1) { return PROBE(CERASTES_CHECK(1)); }
