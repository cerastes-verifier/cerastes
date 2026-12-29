#include <cerastes.h>
#include <cstddef>
#include <cstdint>
#include <vector>
#include <string>
#include <atomic>
#include <limits>
#define G(a, b) a##_##b
#define H(a, b) a##__##b
#define MEMBER(n) m_##n
static int G(app, size)() { return 1; }
static int H(app, step)() { return 1; }
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    int MEMBER(value) = 1;
    return MEMBER(value);
}
