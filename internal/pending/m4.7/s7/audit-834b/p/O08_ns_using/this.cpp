#include <cerastes.h>
#include <stddef.h>
#include <limits.h>
namespace N { constexpr int K = 4; }
using N::K;
namespace Q = N;
[[cerastes::pure]] int f(int x) { using namespace N; return x + K + Q::K; }
int main() { return 0; }
