#include <string>
#include <string_view>
#include <vector>
#include <map>
#include <span>
#include <memory>
#include <array>
#include <optional>
#include <functional>
#include <deque>
#include <list>
#include <unordered_map>
#include <mutex>
#include <cstdio>
#define XS_(x) #x
#define XS(x) XS_(x)
#ifdef _GLIBCXX_RELEASE
// the draft's line, as the planning's spike wrote it (version, the always-defined name by value, the undefined-by-default names by spelling)
static_assert(_GLIBCXX_RELEASE == (CHECK_MAJOR) && _GLIBCXX_USE_CXX11_ABI == 1
              && __builtin_strcmp(XS(_GLIBCXX_DEBUG), "_GLIBCXX_DEBUG") == 0
              && __builtin_strcmp(XS(_GLIBCXX_DEBUG_PEDANTIC), "_GLIBCXX_DEBUG_PEDANTIC") == 0
              && __builtin_strcmp(XS(_GLIBCXX_PARALLEL), "_GLIBCXX_PARALLEL") == 0, "LINE_FAILS");
#else
static_assert(_LIBCPP_VERSION / 10000 == (CHECK_MAJOR) && _LIBCPP_ABI_VERSION == 1, "LINE_FAILS");
#endif
int main()
{
    std::printf("%zu %zu %zu %zu %zu %zu %zu %zu %zu %zu %zu %zu %zu %zu %zu %zu\n", sizeof(std::string), sizeof(std::vector<int>), sizeof(std::vector<int>::iterator),
                sizeof(std::map<int, int>), sizeof(std::span<int>::iterator), sizeof(std::string_view::iterator), sizeof(std::string::iterator),
                sizeof(std::unique_ptr<int[]>), sizeof(std::array<int, 3>::iterator), sizeof(std::optional<int>), sizeof(std::function<void()>),
                sizeof(std::deque<int>), sizeof(std::list<int>), sizeof(std::unordered_map<int, int>), sizeof(std::mutex), sizeof(std::vector<bool>));
}
