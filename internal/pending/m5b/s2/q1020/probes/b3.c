#include <cerastes.h>
#define ID(...) __VA_ARGS__
#define F(...) G(__VA_ARGS__) 
int F CERASTES_ENSURES(r, r == 1) (int x);
ID(int F CERASTES_ENSURES(r, r == 1) (int x)) { return 1; }
