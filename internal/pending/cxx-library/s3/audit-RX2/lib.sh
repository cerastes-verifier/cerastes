S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s3; A=$S/audit-RX2
H='#include <utility>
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
'
C='CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 4)'
mk() { printf '%s%s\nint f(int n) %s { return (int)sizeof(std::pair<short, %s>); }\n' "$H" "$2" "$C" "$3" > $P/$1.cpp; }
