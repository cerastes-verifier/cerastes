// expect: verified
// expect: native-ok
// Pins: record 0084 C7 (v), the accepted side of the check behind the macro expansion: what stands in front of a pair of empty braces names no type (a declarator, an operator, `=`, a comma, a bracket, the `)` of a condition or a function, the
// `]` of a contract, `else`), heads an enumeration or a namespace, or names a type that every compiler reads alike (a fundamental type's words, an enumeration, a plain typedef of a verified file, a structure in a declarator); a variable named like an
// alias of the library's (`pointer`, `iterator` and `size_type`, which `<string>` declares) behind a fundamental type's `*` or behind a word, so that the braces are the variable's; a class template of `<cerastes.h>` (`cerastes::seq<..>{}` in a `check`, with class templates' arguments inside its own too: the tokens alone say where the arguments begin); and `T(0)`, the way out of what is refused. The pairs that end a function's head stand in headers/empty_braces_at_the_end_of_a_head.h, since an empty body has nothing to mutate. `main` runs each function to the value that its contract states. The twin: negative/empty_braces_that_hide_no_type_wrong.cpp
#include <cerastes.h>
#include <cstddef>
#include <string>
#include <vector>
#include "headers/empty_braces_at_the_end_of_a_head.h"

enum Blank {};
enum Based : int {};
namespace Quiet {}
namespace Space { enum Level { LOW, HIGH }; }
enum Mode { OFF, ON };
using Count = int;
typedef const int* Where;
using Amount = decltype(0);
struct Pair { int x; int y; };
// (`iterator` is also the name of an alias of the library's)
struct iterator { int at; };

int pick(int) CERASTES_ENSURES(r, r == 1) { return 1; }

// a declarator under the name of a computed alias, which would be refused in front of braces that make a value
int of_a_declarator_named_like_a_type()
    CERASTES_ENSURES(r, r == 0)
{
  int Amount{};
  return Amount;
}

int of_a_head_and_a_body(int k)
    CERASTES_ENSURES(r, r == k)
{
  behind_parentheses();
  behind_noexcept();
  behind_a_contract();
  behind_a_trailing_void();
  behind_a_trailing_alias();
  if (k == 0) {} else {}
  {}
  return k;
}

int of_declarators()
    CERASTES_ENSURES(r, r == 0)
{
  Count n{};
  Count a{}, b{};
  Mode m{};
  Space::Level level{};
  Where w{};
  int* p{};
  Pair q{};
  // a field's name in front of braces, in a designated initializer
  Pair r{.x{}, .y{}};
  auto k = int{};
  Count d = {};
  d = {};
  int zeros[2]{};
  return n + a + b + static_cast<int>(m) + static_cast<int>(level) + (w == nullptr ? 0 : 1) + (p == nullptr ? 0 : 1) + q.x + q.y + r.x + r.y + k + d + zeros[0] + zeros[1];
}

int of_values()
    CERASTES_ENSURES(r, r == 1)
{
  int sum = int{} + static_cast<int>(bool{}) + static_cast<int>(unsigned{}) + (int)Count{} + Count{};
  if (Mode{} == OFF && Space::Level{} == Space::LOW && Where{} == nullptr && !bool{})
  {
    sum += pick(Count{});
  }
  return sum + (sum == 1 ? Count{} : int{});
}

int of_an_empty_list_as_an_argument()
    CERASTES_ENSURES(r, r == 1)
{
  return pick({});
}

int of_the_way_out()
    CERASTES_ENSURES(r, r == 0)
{
  std::size_t n = std::size_t(0);
  return static_cast<int>(n) + static_cast<int>(std::size_t(0)) + Count(0) + static_cast<int>(Mode(0));
}

// variables named like aliases of the library's: the braces are the variable's, and no type is named in front of them
int of_a_variable_named_like_a_library_alias()
    CERASTES_ENSURES(r, r == 0)
{
  int* pointer{};
  const char* iterator{};
  Count size_type{};
  int value_type{};
  return (pointer == nullptr ? 0 : 1) + (iterator == nullptr ? 0 : 1) + size_type + value_type;
}

// a class of the program named like a library's alias, in a declarator
int of_a_class_named_like_a_library_alias()
    CERASTES_ENSURES(r, r == 0)
{
  iterator i = {};
  return i.at;
}

// `X<..>{}` over a class template, with template arguments inside its arguments too: the `<` that begins them is certain by the tokens alone
void of_a_class_template_of_cerastes_h()
{
  CERASTES_CHECK(cerastes::seq<int>{}.size() == 0);
  CERASTES_CHECK(cerastes::seq<std::vector<std::vector<int>>::size_type>{}.size() == 0);
}

int main()
    CERASTES_ENSURES(r, r == 0)
{
  of_a_class_template_of_cerastes_h();
  if (of_a_head_and_a_body(3) != 3 || of_declarators() != 0 || of_values() != 1 || of_an_empty_list_as_an_argument() != 1 || of_a_declarator_named_like_a_type() != 0 || of_the_way_out() != 0 || of_a_variable_named_like_a_library_alias() != 0 || of_a_class_named_like_a_library_alias() != 0)
  {
    return 1;
  }
  return 0;
}
