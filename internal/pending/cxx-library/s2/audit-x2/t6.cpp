#include <cerastes.h>
#include <type_traits>
#include <vector>
int pk(int) CERASTES_ENSURES(r, r == 0) { return 0; }
int pk(long) CERASTES_ENSURES(r, r == 1) { return 1; }
void ey(int); void ez(); void en() noexcept;
__attribute__((noreturn)) void éx(int);
typedef std::conjunction<std::bool_constant<__is_same(decltype(&éx), decltype(&ey))>, std::allocator<long>>::value_type T;
int f() CERASTES_ENSURES(r, r == 1) { T t = 0; return pk(t); }
int main() { return f() == 1 ? 0 : 1; }
