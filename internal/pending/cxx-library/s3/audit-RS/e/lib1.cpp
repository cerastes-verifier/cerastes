#include <algorithm>
#include <format>
#include <cstdio>
using F = std::formatter<int>;
int main() { std::printf("%zu | %zu %zu %zu %zu %zu\n", sizeof(F), sizeof(std::ranges::in_found_result<F>), sizeof(std::ranges::in_out_result<F, short>), sizeof(std::ranges::in_out_result<F, char>), sizeof(std::ranges::in_in_out_result<F, char, char>), sizeof(std::ranges::in_out_result<char, F>)); }
