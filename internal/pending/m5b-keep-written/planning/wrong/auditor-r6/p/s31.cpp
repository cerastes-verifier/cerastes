#include <string>
#include <cerastes.h>
#include <mutex>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  return (int)sizeof(std::mutex::native_handle_type);
}
int main() { return f(1); }
