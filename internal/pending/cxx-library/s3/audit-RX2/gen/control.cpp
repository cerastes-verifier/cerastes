#include <utility>
#include <map>
#include <string>
#include <tuple>
#include <deque>
#include <span>
#include <memory_resource>
#include <type_traits>
#include <iterator>
#include <memory>
#include <vector>
#include <list>
#include <atomic>
#include <optional>
#include <unordered_set>
#include <unordered_map>
#include <functional>
struct SC { const int c; };
struct SV { volatile int v; };
struct SA { int a[3]; };
struct SB { int b : 3; int : 0; char c; };
union UC { const int c; char d; };
enum E { e1 = 1 };
enum class EC : char { x };
template<class T> struct Id { typedef T type; };
static_assert(sizeof(std::pair<short, typename Id<std::unordered_set<char>>::type::value_type>) == 7777, "std::unordered_set<char>::value_type 4");
