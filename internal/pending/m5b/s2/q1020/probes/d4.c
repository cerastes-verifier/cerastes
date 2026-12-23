#include <cerastes.h>
#define STR(...) #__VA_ARGS__
#define XSTR(...) STR(__VA_ARGS__)
constexpr int K = sizeof(XSTR(CERASTES_CHECK(1)));
int h(void) CERASTES_ENSURES(r, r > 1) { return K; }
int g(void) CERASTES_ENSURES(r, r > 1) { struct { unsigned b : sizeof(XSTR(CERASTES_CHECK(1))) > 1 ? 9 : 3; } s; s.b = 1; return 2; }
