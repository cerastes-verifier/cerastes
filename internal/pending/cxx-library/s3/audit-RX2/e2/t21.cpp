#include <vector>
#include <iterator>
#include <cerastes.h>
using It = std::vector<int>::iterator; using V = std::iterator_traits<It>::value_type; using D = std::vector<std::iterator_traits<It>::difference_type>; using R = std::reverse_iterator<It>;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }
