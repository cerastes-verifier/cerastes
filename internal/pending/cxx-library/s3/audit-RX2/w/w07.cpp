#include <utility>
#include <type_traits>
#include <iterator>
#include <memory>
#include <vector>
#include <optional>
#include <atomic>
#include <unordered_set>
#include <variant>
#include <string>
#include <cerastes.h>
struct SC { const int c; };
typedef std::pair<short, int> e5; typedef std::pair<short, char> e6;
int  pick(char (*)[1]);
char pick(char (*)[2]);
typedef std::vector<char>::iterator It; typedef std::iterator_traits<It> I;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 4) { return (int)sizeof(std::pair<short, I::value_type>); }
