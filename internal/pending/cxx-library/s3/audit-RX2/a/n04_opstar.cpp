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

#include <stdlib.h>
struct It { typedef std::input_iterator_tag iterator_category; typedef int value_type; typedef long difference_type; typedef int* pointer; typedef int& reference; decltype(pick((char (*)[2 - noexcept(abs(1))])nullptr)) operator*() const; };
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 4) { return (int)sizeof(std::pair<short, std::reverse_iterator<It>::reference>); }
