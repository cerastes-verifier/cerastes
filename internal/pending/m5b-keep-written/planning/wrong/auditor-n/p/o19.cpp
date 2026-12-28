#include <cerastes.h>
constexpr int kEmpty[3] = {};
constexpr char kName[] = "abc";
static int g_count;
int g_arr[4] = {1, 2};
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 98)
{
  return kEmpty[2] + kName[1];
}
int main() { return f(1) == 98 ? 0 : 1; }
