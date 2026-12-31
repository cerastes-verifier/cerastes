#include <cerastes.h>
#include <algorithm>
#include <any>
#include <array>
#include <atomic>
#include <bitset>
#include <charconv>
#include <chrono>
#include <complex>
#include <condition_variable>
#include <deque>
#include <filesystem>
#include <forward_list>
#include <fstream>
#include <functional>
#include <future>
#include <iostream>
#include <iterator>
#include <list>
#include <map>
#include <memory>
#include <memory_resource>
#include <mutex>
#include <optional>
#include <queue>
#include <random>
#include <ranges>
#include <regex>
#include <set>
#include <shared_mutex>
#include <span>
#include <sstream>
#include <stack>
#include <string>
#include <string_view>
#include <thread>
#include <tuple>
#include <typeindex>
#include <unordered_map>
#include <unordered_set>
#include <variant>
#include <vector>
#include <stop_token>
#include <semaphore>
#include <latch>
#include <barrier>
#include <source_location>
#include <coroutine>
#include <format>
#include <compare>
#include <numeric>
#include <valarray>
#include <system_error>
struct P { int x; char c; };
unsigned long a001() { return sizeof(std::string); }
unsigned long a002() { return sizeof(std::wstring) + alignof(std::wstring); }
unsigned long a003() { return sizeof(std::u8string) + alignof(std::u8string); }
unsigned long a004() { return sizeof(std::string_view) + alignof(std::string_view); }
unsigned long a005() { return sizeof(std::vector<int>) + alignof(std::vector<int>); }
unsigned long a006() { return sizeof(std::vector<bool>) + alignof(std::vector<bool>); }
unsigned long a007() { return sizeof(std::vector<std::string>) + alignof(std::vector<std::string>); }
unsigned long a008() { return sizeof(std::map<std::string, std::vector<int>>) + alignof(std::map<std::string, std::vector<int>>); }
unsigned long a009() { return sizeof(std::multimap<int, P>) + alignof(std::multimap<int, P>); }
unsigned long a010() { return sizeof(std::set<std::string>) + alignof(std::set<std::string>); }
unsigned long a011() { return sizeof(std::unordered_map<std::string, int>) + alignof(std::unordered_map<std::string, int>); }
unsigned long a012() { return sizeof(std::unordered_set<int>) + alignof(std::unordered_set<int>); }
unsigned long a013() { return sizeof(std::unordered_multimap<int, P>) + alignof(std::unordered_multimap<int, P>); }
unsigned long a014() { return sizeof(std::list<P>) + alignof(std::list<P>); }
unsigned long a015() { return sizeof(std::forward_list<P>) + alignof(std::forward_list<P>); }
unsigned long a016() { return sizeof(std::deque<std::string>) + alignof(std::deque<std::string>); }
