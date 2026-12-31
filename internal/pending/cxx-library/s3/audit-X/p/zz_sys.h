#pragma GCC system_header
#include <type_traits>
extern "C" long imaxabs(long);
extern long k;
typedef std::remove_const_t<int> hearlier; typedef std::remove_const_t<char> hearlier2;
typedef std::remove_const_t<std::conditional_t<noexcept(imaxabs(k)), int, char>> T9;
