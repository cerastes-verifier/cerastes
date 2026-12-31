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
char pk(std::true_type*); int pk(std::false_type*); char pn(int); int pn(void*);  struct It { int x; typedef std::input_iterator_tag iterator_category; typedef int value_type; typedef long difference_type; typedef int* pointer; typedef int& reference; decltype(pk((std::is_trivial<SC>::type*)nullptr)) operator*() const; };
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 4) { return (int)sizeof(std::pair<short, std::reverse_iterator<It>::reference>); }
