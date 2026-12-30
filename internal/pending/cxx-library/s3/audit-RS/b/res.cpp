#include <future>
#include <algorithm>
#include <list>
#include <cstdio>
using R = std::ranges::in_found_result<std::ranges::in_found_result<long>>;
int main() { printf("%zu %zu %zu\n", sizeof(R), sizeof(std::__future_base::_Result<R>), sizeof(std::_List_node<R>)); }
