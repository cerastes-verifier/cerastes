#include <cerastes.h>
#define STR(...) #__VA_ARGS__
#define XSTR(...) STR(__VA_ARGS__)
constexpr int K = sizeof(XSTR(CERASTES_CHECK(1)));
enum E { N = "" XSTR(CERASTES_CHECK(1))[0] == '[' };
int h() CERASTES_ENSURES(r, r > 1) { return K; }
int g() CERASTES_ENSURES(r, r == 1) { return N; }
int i() CERASTES_ENSURES(r, r == 1) { if constexpr (sizeof(XSTR(CERASTES_CHECK(1))) > 1) return 1; else return 2; }
