#include <climits>
#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <limits>
#include <cerastes.h>
enum Color { Red, Green, Blue, kColors };
enum class Mode { A, B, Last };
struct Cfg { static constexpr int N = 3; static const int M = 4; enum { K = 5 }; int m; };
struct Buf { int data[Cfg::N + 1]; unsigned char raw[sizeof(int) * 2]; };
constexpr int kTab[3] = {2, 3, 4};
constexpr std::size_t kSz = 4;
const int kC = kTab[1];
template <class T, int N> struct Arr { T d[N]; T e[N * 2]; };
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  int a[4] = {};
  int b1[sizeof(a) / sizeof(*a)] = {};
  int b2[sizeof(a) / sizeof(a[0]) + 1] = {};
  int b3[kSz + 1] = {};
  int b4[1 << 3] = {};
  char b5['z' - 'a' + 1] = {};
  int b6[kColors] = {};
  int b7[Cfg::N] = {};
  int b8[Cfg::K + Cfg::M] = {};
  int b9[static_cast<int>(Mode::Last) + 1] = {};
  int b10[std::size_t{4}] = {};
  int b11[(std::size_t)4] = {};
  int b12[std::size_t(4)] = {};
  char b13[CHAR_BIT * sizeof(int)] = {};
  char b14[BUFSIZ > 16 ? 16 : BUFSIZ] = {};
  int b15[alignof(int) * 2] = {};
  int b16[kTab[2]] = {};
  int b17[kC] = {};
  int b18[1'0] = {};
  int b19[sizeof "abc"] = {};
  int b20[UCHAR_MAX + 1] = {};
  int b21[sizeof(Cfg)] = {};
  int b22[sizeof(Cfg::m)] = {};
  int b23[true ? 3 : 4] = {};
  int b24[(3)] = {};
  int b25[INT8_MAX] = {};
  int b26[0x10u] = {};
  const int loc = 3; const int loc2 = loc * 2;
  int b27[loc2] = {};
  constexpr int cl = 3;
  int b28[cl + 1] = {};
  static constexpr int sc = 3;
  int b29[sc + 1] = {};
  int b30[2][3] = {};
  int b31[sizeof(b30) / sizeof(b30[0])] = {};
  int b32[-(-3)] = {};
  int b33[~0u > 5 ? 2 : 1] = {};
  constexpr int lt[2] = {2, 3};
  int b34[lt[1]] = {};
  constexpr int lt2[2][2] = {{2, 3}, {1, 2}};
  int b35[lt2[0][1]] = {};
  int b36[int(3)] = {};
  int b37[static_cast<int>(true) + 1] = {};
  int b38[sizeof(int) == 4 ? 2 : 3] = {};
  int b39[(int)kSz] = {};
  int b40[EOF + 5] = {};
  return n;
}
int main() { return f(1); }
