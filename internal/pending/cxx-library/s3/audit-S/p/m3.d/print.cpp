#define _LIBCPP_ABI_NO_ITERATOR_BASES 1
#define _LIBCPP_HARDENING_MODE _LIBCPP_HARDENING_MODE_DEBUG
#define _LIBCPP_ABI_BOUNDED_ITERATORS 1
#define _LIBCPP_ABI_ALTERNATE_STRING_LAYOUT 1
#define _GLIBCXX_ASSERTIONS 1
#define _GLIBCXX_CONCEPT_CHECKS 1

#include <string>
#include <vector>
#include <map>
#include <list>
#include <memory>
#include <span>
#include <optional>
#include <sstream>
#include <locale>
#include <ios>
#include <cstdio>
int main(){
  std::printf("%lld\n", (long long)sizeof(std::string));
  std::printf("%lld\n", (long long)alignof(std::string));
  std::printf("%lld\n", (long long)sizeof(std::vector<int>));
  std::printf("%lld\n", (long long)alignof(std::vector<int>));
  std::printf("%lld\n", (long long)sizeof(std::vector<int>::iterator));
  std::printf("%lld\n", (long long)alignof(std::vector<int>::iterator));
  std::printf("%lld\n", (long long)sizeof(std::map<int, int>));
  std::printf("%lld\n", (long long)alignof(std::map<int, int>));
  std::printf("%lld\n", (long long)sizeof(std::list<int>));
  std::printf("%lld\n", (long long)alignof(std::list<int>));
  std::printf("%lld\n", (long long)sizeof(std::shared_ptr<int>));
  std::printf("%lld\n", (long long)alignof(std::shared_ptr<int>));
  std::printf("%lld\n", (long long)sizeof(std::optional<std::string>));
  std::printf("%lld\n", (long long)alignof(std::optional<std::string>));
  std::printf("%lld\n", (long long)sizeof(std::stringstream));
  std::printf("%lld\n", (long long)alignof(std::stringstream));
  std::printf("%lld\n", (long long)sizeof(std::locale));
  std::printf("%lld\n", (long long)alignof(std::locale));
  std::printf("%lld\n", (long long)sizeof(std::ios_base));
  std::printf("%lld\n", (long long)alignof(std::ios_base));
  std::printf("%lld\n", (long long)sizeof(std::vector<bool>));
  std::printf("%lld\n", (long long)alignof(std::vector<bool>));
  std::printf("%lld\n", (long long)sizeof(std::string::iterator));
  std::printf("%lld\n", (long long)alignof(std::string::iterator));
  std::printf("%lld\n", (long long)sizeof(std::unique_ptr<int[]>));
  std::printf("%lld\n", (long long)alignof(std::unique_ptr<int[]>));
}
