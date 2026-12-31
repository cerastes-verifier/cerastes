#include <utility>
#include <type_traits>
#include <memory>
#include <vector>
#include <cerastes.h>
extern "C" long imaxabs(long);
long k;
struct Node { int v; };
typedef std::pair<Node, long> e7; typedef std::type_identity_t<long> e8; typedef std::type_identity<long> e9; typedef std::type_identity_t<int(long)> e10;
typedef std::type_identity_t<void()> e11; typedef std::type_identity_t<void() noexcept> e12;
typedef void FN() noexcept(noexcept(imaxabs(k)));
char ow(void (*)()); int ow(void (*)() noexcept);
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return (int)sizeof(decltype(ow((std::type_identity_t<FN>*)nullptr))); }
