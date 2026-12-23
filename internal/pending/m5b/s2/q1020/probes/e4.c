#include <cerastes.h>
#define ID(...) __VA_ARGS__
int g CERASTES_PURE (int x);
int f CERASTES_NOT_INVALIDATING (int x) { return x; }
