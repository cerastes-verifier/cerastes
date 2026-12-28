# Re-read Z3: `EmptyBraces` on S/frozen/asm5, findings rerun on asm6 (Opus, 2026-12-28, 16:24 to 16:47 New York)

- W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written
- S = W/build/m5b-keep-written/b2
- D = S/auditor-Z3 (programs, scripts, outputs)

## Verdict

**One blocking cause, open on asm5 and on asm6.** `opening_angle` takes a less-than behind a function's name for the start of a template argument list. It then stops at the wrong `<`, and an inner class template vouches for the outer computed alias. **asm6 widens it:** two more forms verify that asm5 refuses, one of them in evaluated code.

- It is the road you asked about (a function that shares a class template's name). It also works for a function of any name.
- It is older than the session: p3base and asm3 accept `co_c.cpp` too (by the hook).
- Z2's two findings are gone: I ran 37 of its programs on asm5. All are refused except `t_g.cpp`, a control without braces.
- I found no other wrong program.

## Blocking

### B-1. `n::f < n::f` inside a template argument list

`D/h/co_g.cpp`, whole:

    #include <cerastes.h>
    #include <string>
    #include <tuple>
    #include <type_traits>
    #include <utility>
    namespace n { int f(int k) CERASTES_ENSURES(r, r == k) { return k; } }
    int main() CERASTES_ENSURES(r, r == 4)
    {
        return (int)sizeof(std::conditional_t<(sizeof(std::string) == 24), int, std::integral_constant<bool, n::f < n::f>>{});
    }

"Verified" means the prover ran and the exit status was 0. Binaries are g++-16 `-O0 -O2`, then clang++-21 `-O0 -O2`, all `-std=c++20 -w`.

| Program | Form | asm5 | asm6 | Claim | Binaries |
|---|---|---|---|---|---|
| `D/h/co_g.cpp` | above, plain `{}` | **verified** | **verified** | 4 | 1 1 1 1 |
| `D/h/co_p.cpp` | the same in parentheses | **verified** | not run | 4 | 1 1 1 1 |
| `D/h/te_g.cpp` | picks an overload, evaluated: `g((std::tuple_element_t<(sizeof(std::string) == 24), std::tuple<long, int, std::integral_constant<bool, n::f < n::f>>>{}))` | refused | **verified** | 1 | 2 2 2 2 |
| `D/h/te_sz.cpp` | the same under `sizeof` | refused | **verified** | 4 | 8 8 8 8 |
| `D/h/te_loop.cpp` | the same in an `if` that must not be entered | refused | **verified** | 0 | 7 7 7 7 |
| `D/f/nsfun.cpp` | the function is called `plus`, as `std::plus` is: `std::conditional_t<n::plus < n::plus \|\| (sizeof(std::string) == 24), int, long>{/**/}` | refused | **verified** | 1 | 2 2 2 2 |
| `D/f/min_sizeof.cpp` | the function is called `pair`, plain `{}`, under `sizeof` | refused | **verified** | 4 | 8 8 8 8 |

**Commands**
- `BUILD=asm5 FULL=1 D/hook.sh <file>` or `BUILD=asm6 FULL=1 D/hook.sh <file>` runs the prover; without `FULL=1` it runs the hook.
- `D/native.sh <file>` runs the binaries.

**Controls, refused**
- `D/h/te_ctl.cpp`: the comparison in parentheses (asm5 and asm6).
- `D/f/ctl_othername.cpp`: `nsfun` with a function name that no class template has (asm6).

**Cause**
- `begins_arguments` accepts a name with `kFunction` and without `kValue`. In `n::f < n::f` that `<` is a less-than.
- In `co_g` the `>>` gives depth 2. The less-than uses one level and `integral_constant<` the other, so `conditional_t` is never asked about.
- On asm5, `te_*` were saved only by `tuple`'s constructors, which carry `kFunction`. asm6 no longer counts that bit.
- In `nsfun` the less-than itself is returned, and `plus` counts as a class template.
- `head_of_a_class_or_namespace` uses the same walk. By reading, `…, struct X<n::f < n::f>>{}` passes there too.

**Fix direction (not built or tested)**
1. `begins_arguments`: refuse `kFunction` as it refuses `kValue`.
2. `at_name` for `X<..>{}`: keep refusing `kFunction`.
3. `record_braced_names`: give constructors, destructors and deduction guides no `kFunction`. No expression can name a constructor in front of a less-than, so `cerastes::seq<int>{}` should then pass.

The cost is that lists holding a function template's arguments, or a name that a library function also has, are refused. The 9,580 scan would have to be repeated. `co_g`, `te_g` and `nsfun` need must-fail tests and self-test rows. The self-test table has `Ctor` as `kClassTemplate | kClass | kFunction`, which cannot tell a constructor from `n::plus`.

**EDG hides part of this.** It reads `plus <` and `::plus <` as template arguments and stops with an error, though both compilers accept `::plus < ::plus`. Only the form qualified by a namespace gets through (`D/n`, `D/c/Q_blkfun.cpp`).

## Every way the scan accepts a pair

"Shown" means by the grammar or by a run, as stated.

| Accepted | Why no type is hidden |
|---|---|
| Nothing, an operator, `,` `=` `(` `{` `:` `;` `}`, a keyword or a literal in front | Shown: no type ends there. `T({})` and `static_cast<T>({})` are errors in the front end. |
| A fundamental type's word in front | Shown: the type is written out. |
| `]` in front | Shown: an array bound, `new` (refused), or an attribute. Neither compiler accepts `T [[x]] {}`. |
| `()`, or the `)` of `if`, `while`, `for`, `switch`, `catch`, `noexcept`, `requires`, `alignas`, `asm` | Shown: these take the parentheses themselves. |
| `(..)` behind an attribute's word | Shown: neither compiler accepts `T __attribute__((..)) {}`. In `(T __attribute__((..))){}` the last token is no name, so it is refused. |
| `(..)` behind a name or a fundamental word | Shown: a function or a declarator. |
| **`(..)` behind `]`** | **Not shown.** Meant for a lambda, but `[[likely]] (T){} …` and `delete[] (T*){}` pass too. See should-fix 1. |
| `-> decltype(..) {}` | Shown: no expression has `->` in front of `decltype(..) {}`. |
| `final`, `override` | Shown: only when no type has the name. |
| `*`, `&` or a qualifier in front of the braces | Shown: the name or `)` behind them is judged. |
| Head of a class, enumeration or namespace | Shown for heads without template arguments. With them, open as in B-1. |
| A name without arguments, bits without `kOtherType` | Shown as far as the table is complete (next section). |
| **`X<..>{}`** | **Broken, B-1.** With the right `<`, the value is a class. |
| (4) A word directly in front of the name | Shown for `-std=c++20`: no expression ends in a name or fundamental word directly before another name. `new` and conversion functions are refused elsewhere. See should-fix 2. |
| (4) `int * T{}` | Shown: the same reason. |

## Names missing from the table

I found none that opens a road.
- **A value in front of a less-than, sharing a class template's name:** local, `const` local, namespace variable, enumerator, member through `.` and `->`, unused `static`, array and function pointer are all refused by the scan.
- **Refused for another reason first:** `extern` variable, static member, member function, a contract's result name, a parameter in its own declaration.
- **A computed alias that shares a variable's name:**
  - In a block or a `for` header (`typedef` and `using`) the scan refuses it.
  - In an `if` or `switch` header, a statement expression or a class, another rule refuses it.
- **A pointer typedef over a computed type:** `braced_type` calls it plain, because `is_fundamental_or_pointer_to_one` skips the pointee's typedefs. The declaration refuses it for `conditional_t` and `underlying_type_t` (`D/a/B_ptr2.cpp`, `D/b/P_ptr*.cpp`). The scan alone would not.

## Should fix

1. **`[[attr]] (T){}`: let only a lambda's `]` pass.** Today the compound literal keeps its written type, and that gate refuses (`D/a/A_attr*.cpp`, `D/b/U_attr.cpp`). `delete` is refused as an expression. Point (1) of the record should say the same.
2. **`typeof` is missing from the keyword list.**
   - EDG reads `typeof T{} y` without parentheses even with `--std=c++20`, so `declaration_word` would take `typeof` for a declaration.
   - Both compilers refuse `typeof` with `-std=c++20`. I did not try `gnu++20`. `__typeof__` is refused correctly.
3. **Judge the pointee's typedefs in `braced_type`,** so that the scan does not depend on the declaration's gate.

## Word operators

By reading, the standard's word operators and `__extension__`, `__real__`, `__imag__`, `__alignof__` are in the list. `_Alignof` and `__datasizeof` are not, but a reserved word never counts as a declaration word, so they are refused. `typeof` is the only gap I found.

## Not reached

- Z2's `s_*`, `f1_*`, `d_*` and `v_*` programs, and Z's 33.
- Pairs from a system header's macro or a user's header; `gnu++20`; `--stdlib=libstdc++`.
- `run_tests.py` and the self-tests.
- asm6 beyond the findings, their controls and the probes in `D/b`, `D/c`, `D/n`. The first 42 probes (`D/a`) ran on asm5 only.
- The trailing return type that is a plain alias of `void`.

## Conduct

At most four verifier runs at a time, all through `memrun` with `MEM_ONE=16G`; compilers ran beside them. asm5's checksums match; I did not check asm6's. I wrote only under D and in my scratchpad, and left no process running.

