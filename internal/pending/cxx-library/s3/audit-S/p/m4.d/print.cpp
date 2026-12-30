#define _GNU_SOURCE 1
#define _FORTIFY_SOURCE 3
#define NDEBUG 1
#define _REENTRANT 1
#define _FILE_OFFSET_BITS 64
#define _TIME_BITS 64
#define _GLIBCXX_SANITIZE_VECTOR 1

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
