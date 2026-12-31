S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s3
H='#include <utility>
#include <type_traits>
#include <limits>
#include <array>
#include <cerastes.h>
struct SC { const int c; };
typedef std::remove_const_t<int> earlier; typedef std::remove_const_t<char> earlier2;
typedef std::pair<short, int> e5; typedef std::pair<short, char> e6;
'
C='CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 4)'
Z="int f(int n) $C { return (int)sizeof(std::pair<short, std::conditional_t<"
ZZ=', char, int>>); }'
mk() { printf '%s%s\n' "$H" "$2" > $P/$1.cpp; }
