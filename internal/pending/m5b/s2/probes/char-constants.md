# Unsigned character constants in #if: EDG differs from gcc and clang (found by edg-fork-i, M5b session 2)

Fork tip 088182e8b1 (stock configuration); not run on unmodified upstream (Part U's job). C23/C++20 [cpp.cond]:
every unsigned integer type acts as uintmax_t in #if. EDG computes char8_t and char16_t operands as int and char32_t
as a 32-bit unsigned int. Consequence: another group is compiled than by gcc and clang. No wrap and no conversion
diagnostic is involved for r1 and the complement of r2. Each '#warning' that prints is a condition that was TRUE.

## r1.cpp (the .c file is the same text)
```
#if u'a' > -1
#warning u-signed
#endif
#if U'a' > -1
#warning U-signed
#endif
#if u8'a' > -1
#warning u8-signed
#endif
```
```
$ g++ -std=c++20 -fsyntax-only r1.cpp 
    (exit 0)
$ clang++-21 -std=c++20 -fsyntax-only r1.cpp 
    (exit 0)
$ gcc -std=c2x -fsyntax-only r1.c 
    (exit 0)
$ clang-21 -std=c2x -fsyntax-only r1.c 
    (exit 0)
$ cpfe --no_code_gen --no_wrap_diagnostics --c++20 r1.cpp 
    directive: u-signed
    directive: U-signed
    directive: u8-signed
    (exit 0)
$ cpfe --no_code_gen --no_wrap_diagnostics --c++20 --clang_version=210108 r1.cpp 
    directive: u-signed
    directive: U-signed
    directive: u8-signed
    (exit 0)
$ cpfe --no_code_gen --no_wrap_diagnostics --c23 r1.c 
    directive: u-signed
    directive: U-signed
    directive: u8-signed
    (exit 0)
```

## r2.cpp (the .c file is the same text)
```
#if ~U'a' <= 0xFFFFFFFF
#warning complement-is-32-bit
#endif
#if U'\x10000' * U'\x10000' == 0
#warning product-wrapped-at-32-bits
#endif
```
```
$ g++ -std=c++20 -fsyntax-only r2.cpp 
    (exit 0)
$ clang++-21 -std=c++20 -fsyntax-only r2.cpp 
    (exit 0)
$ gcc -std=c2x -fsyntax-only r2.c 
    (exit 0)
$ clang-21 -std=c2x -fsyntax-only r2.c 
    (exit 0)
$ cpfe --no_code_gen --no_wrap_diagnostics --c++20 r2.cpp 
    directive: complement-is-32-bit
    directive: product-wrapped-at-32-bits
    (exit 0)
$ cpfe --no_code_gen --no_wrap_diagnostics --c++20 --clang_version=210108 r2.cpp 
    directive: complement-is-32-bit
    directive: product-wrapped-at-32-bits
    (exit 0)
$ cpfe --no_code_gen --no_wrap_diagnostics --c23 r2.c 
    directive: complement-is-32-bit
    directive: product-wrapped-at-32-bits
    (exit 0)
```

gcc/g++ 15.2.0 (Ubuntu), Ubuntu clang 21.1.8. EDG_BASE=bases/docker/dev-env/gcc.
cerastes refuses u, U and u8 character constants on #if lines and in replacement lists today (record 0011 item 4 (c)).
