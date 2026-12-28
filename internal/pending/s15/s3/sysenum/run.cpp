#include <regex>
#include <cstdio>
constexpr int m[2][3] = {{1, 2, 3}, {4, 5, 6}};
constexpr int x = m[0][std::regex_constants::error_collate];
int main() { std::printf("error_collate %d, x %d\n", (int)std::regex_constants::error_collate, x); }
