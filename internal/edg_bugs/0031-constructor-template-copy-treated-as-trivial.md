# 0031 — A copy that a constructor template performs is treated as a trivial copy when the class has a constrained-out defaulted copy constructor

- **Labels:** `bug`
- **Found:** cerastes M5b session 1 (Audit M2). Reproduced on unmodified upstream `6c9d69db9f` (`main`, 2026-12-23)
  by M5b session 2, `linux-clang-debug` preset, clang 21, `EDG_CPFE_USE_ASAN=OFF`, Linux x86-64
- **Status:** open, not fixed
- **Upstream issue:** not filed

## Summary

`B(const B&) requires false = default;` is never viable, so a copy of a `B<T>` calls the constructor template
`B(U&&)`. When a derived class's implicit copy constructor copies the base, the front end takes it for a trivial
(bitwise) copy: the template is not called, the value is wrong at compile time and at run time, and the type traits
say the copy is trivial.

## Reproducer

```c++
template<typename T> struct B {
  int v = 1;
  constexpr B() = default;
  B(const B&) requires false = default;              // never viable
  template<typename U> constexpr B(U&&) : v(7) {}    // so this copies a B<T>
};
struct D : B<int> {};
constexpr int f() { D d; D e = d; return e.v; }
static_assert(f() == 7);
static_assert(!__is_trivially_constructible(D, const D&));
```

Command: `cpfe --c++20 --no_code_gen --no_wrap_diagnostics copy.cpp` (`EDG_BASE=bases/docker/dev-env/gcc`).

**Actual:**

```
"copy.cpp", line 9: error: static assertion failed
  static_assert(f() == 7);
  ^
"copy.cpp", line 9: note: the final comparison was 1 == 7
  static_assert(f() == 7);
                    ^

"copy.cpp", line 10: error: static assertion failed
  static_assert(!__is_trivially_constructible(D, const D&));
  ^
```

**Expected:** no diagnostic, as with `g++ -std=c++20` (15.2.0) and `clang++ -std=c++20` (21.1.8).

At run time (`int main() { D d; D e = d; return e.v; }` with the same classes, non-`constexpr`): the generated C copies
the object bitwise (`__8_21_e = __8_16_d;`) and the program returns 1; GCC's and Clang's return 7.

## Confirmation

Upstream `6c9d69db9f`: both assertions fail with `--c++20`, `--c++23`, `--c++20 --g++ --gnu_version=150200`, `--c++20
--clang --clang_version=210108` and `--c++20 --microsoft`. A direct copy of `B<int>` is right. (`__is_trivially_copyable(D)`
is not in the reproducer: GCC and Clang disagree on it.)

## Suggested fix

Not investigated. The class is judged trivially copyable from the presence of a defaulted copy constructor whose
constraint is not satisfied; a constrained constructor that is not eligible should not count.

## Impact on cerastes

None today: cerastes refuses class template instances and structs with a base. **Unsound if M5 or M7 accepts such a
class** before this is fixed.
