#include <utility>
#include <type_traits>
#include <iterator>
#include <memory>
#include <vector>
#include <cerastes.h>
struct SC { const int c; };
typedef std::pair<short, int> e5; typedef std::pair<short, char> e6;
int  pick(char (*)[1]);
char pick(char (*)[2]);
char pk(std::true_type*); int pk(std::false_type*); char pn(int); int pn(void*);  struct Al { int x; typedef int value_type; typedef decltype(pk((std::is_trivial<SC>::type*)nullptr)) difference_type; int* allocate(std::size_t); void deallocate(int*, std::size_t); };
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 4) { return (int)sizeof(std::pair<short, std::allocator_traits<Al>::size_type>); }
