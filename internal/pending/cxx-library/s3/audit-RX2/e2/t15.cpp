#include <tuple>
#include <string>
#include <utility>
#include <cerastes.h>
using T = std::tuple<int, std::string, double>; using U = std::pair<T, T>; using E = std::tuple_element_t<1, T>; using F = std::tuple_element<0, T>::type;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }
