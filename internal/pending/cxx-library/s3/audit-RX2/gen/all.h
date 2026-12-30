#include <utility>
#include <type_traits>
#include <iterator>
#include <memory>
#include <memory_resource>
#include <vector>
#include <deque>
#include <list>
#include <forward_list>
#include <set>
#include <map>
#include <unordered_set>
#include <unordered_map>
#include <optional>
#include <variant>
#include <tuple>
#include <array>
#include <span>
#include <atomic>
#include <string>
#include <string_view>
#include <stack>
#include <queue>
#include <complex>
#include <valarray>
#include <functional>
#include <initializer_list>
#include <ranges>
#include <regex>
#include <future>
#include <chrono>
#include <bitset>
#include <compare>
struct SC { const int c; };
struct SV { volatile int v; };
struct SA { int a[3]; };
struct SB { int b : 3; int : 0; char c; };
union UC { const int c; char d; };
enum E { e1 = 1 };
enum class EC : char { x };
