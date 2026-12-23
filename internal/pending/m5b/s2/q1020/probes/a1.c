#include <cerastes.h>
#define ID(...) __VA_ARGS__
#define F(...) G(int y)
/* cerastes: declares F with a contract; natively F(int x) is a macro after ID's rescan */
ID(int F CERASTES_ENSURES(result == 1) (int x)) { return 1; }
