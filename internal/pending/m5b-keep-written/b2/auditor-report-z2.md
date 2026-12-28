# Re-read Z2 on S/frozen/asm4 (Opus, 2026-12-28, 15:13 to 15:52 New York), with the coordinator's two points on asm5-try

- W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written
- S = W/build/m5b-keep-written/b2
- A = S/auditor-Z2 (my programs, scripts and outputs)

## Verdict

**Two blocking findings, both in the new scan (C7 (v), `EmptyBraces` in two_readings.cpp).** In both, an empty list still hides a computed type, and the prover verifies a wrong claim.
- **B-1:** a less-than behind a subscript is taken for a lambda's template parameters.
- **B-2:** `… < … && m > ::Y{}` is taken for a declarator or a trailing return type. An ordinary comparison is enough.

Both are gaps, not regressions: one program of each road is accepted by asm3 and p3base too. Both are still open on asm5-try.

**C8: I found nothing.** 1,471 generated layouts on which the compilers differ are all refused.

**Also verified wrongly, outside the two rules:** a cast to a library's enumeration under `decltype` (should fix 1). Whether it blocks is yours to say.

**Commands**
- `A/hook.sh <file>...` runs the hook; "accepted" means exit 3.
- `FULL=1 A/hook.sh <file>...` runs the prover; "verified" means exit 0.
- `BUILD=asm3|p3base|asm5-try` selects another build.
- `A/native.sh <file>...` runs the binaries. Exit statuses are g++-16 `-O0 -O2`, then clang++-21 `-O0 -O2`, with `-std=c++20 -w`.

## Blocking

In both tables every row was verified by the prover on asm4.

### B-1. `a[0] < typename …` in the arguments (`at_name`, the lambda exemption)

`A/b/l_arr.cpp`, with `g(int)` returning 1 and `g(long)` returning 2:

    constexpr int a[1] = {25};
    return g((std::conditional_t<a[0] < typename std::make_signed<int>::type(sizeof(std::string)), long, int>{}));

| Program | Written | Verified as | Binaries |
|---|---|---|---|
| `A/b/l_arr.cpp` | above | 1 | 2 2 2 2 |
| `A/b/l_arrc.cpp` | `Y{/**/}` without the parentheses | 1 | 2 2 2 2 |
| `A/b/l_str.cpp`, `A/c/l_size_t.cpp` | `"\x19"[0] < typename …`, no array needed | 1 | 2 2 2 2 |
| `A/b/l_sz.cpp` | `sizeof(Y{})` | 4 | 8 8 8 8 |
| `A/i/l_enumk.cpp` | the same in an enumerator | 4 | 8 8 8 8 |
| `A/c/l_file.cpp` | in a file-scope `const auto` | 1 | 2 2 2 2 |
| `A/d/l_split.cpp` | `sizeof(hh("ab"))`, no `std::string`: splits the compilers | 1 | 1 1 2 2 |

- `A/i/l_contract2.cpp` has it in a contract and is verified. An exit status cannot show that one.
- **Control:** `A/b/l_ctl.cpp`, the same condition in parentheses, is refused.
- **Cause:** `opening_angle` stops at the inner less-than. In front of it stands `]`, behind it `typename`, and that is accepted as `[]<typename T>`.
- **Fix direction:** drop the exemption, since lambdas with template parameters are refused anyway (`A/a/ttp_lam.cpp`). Otherwise ask for a whole parameter list and an empty or capture `[ ]`.

### B-2. `> ::Y{}` behind an earlier `<` (`at_name`, the walk over the qualifiers)

`A/j/call.cpp`:

    int m = 0; int x = 1;
    return id(x) < 5 && m > ::std::conditional_t<(sizeof(std::string) == 24), int, unsigned>{/**/} - 1 ? 1 : 2;

| Program | What stands before `m > ::Y` | Verified as | Binaries |
|---|---|---|---|
| `A/j/call.cpp` | `id(x) < 5 &&` | 1 | 2 2 2 2 |
| `A/j/sub.cpp`, `par.cpp` | `v[x] < 5 &&`, `(m + x) < 5 &&` | 1 | 2 2 2 2 |
| `A/j/szof.cpp`, `szofx.cpp` | `(int)sizeof(int) < 5 &&`, `sizeof(x) < 5 &&` | 1 | 2 2 2 2 |
| `A/j/k_macro.cpp` | `id(x) < 5 &&`, with `#define ZERO(...) __VA_ARGS__{}` and no comment | 1 | 2 2 2 2 |
| `A/j/k_digraph.cpp` | `id(x) < 5 &&`, `<%%>` for the braces | 1 | 2 2 2 2 |
| `A/j/loop.cpp` | in an `if` that must not be entered | 0 | 7 7 7 7 |
| `A/j/arg.cpp` | two arguments, `two(id(x) < 5, m > ::Y…)` | 1 | 2 2 2 2 |
| `A/c/t_and.cpp`, `t_tern.cpp` | `p->a < b &&` | 1 | 2 2 2 2 |
| `A/b/t_arrow.cpp`, `t_arrow3.cpp` | two arguments, `p->a < b, m > ::Y…` | 1, 2 | 2 2 2 2, 1 1 1 1 |
| `A/j/split.cpp`, `A/d/t_split.cpp` | `sizeof(hh("ab"))` inside `Y` | 1 | 1 1 2 2 |

- With `clang++ -stdlib=libc++`, `call.cpp` gives 1, as verified, and `split.cpp` gives 2.
- **Controls, refused:** `(0)` for the braces (`k_ctl0.cpp`), `std::` without the leading `::` (`nocolon.cpp`), `x < 5` alone (`plain.cpp`). A plain `{}` is caught by the older check at the constant's place (`call_nocomment.cpp`).
- **Cause:** the walk steps from `::` over the greater-than back to the earlier `<`.
  - It then looks at the token before that point: the `x` of `id(x)` counts as a declaration word, and `->` counts as a trailing return type.
  - The name `conditional_t` is never asked about.
- **Fix direction:** do not step over a `>` in that walk; behind `> ::`, judge the name as a type's.

**Both need** must-fail tests and self-test rows. `drafts/asm4` holds no test files, and I did not check test-mutator-G's drafts for these two forms.

## Should fix

1. **A cast to a library's enumeration under `decltype` is verified wrongly (C7 (i), (v)).**
   - `A/i/d_plus0.cpp`: `g(decltype(+std::regex_constants::syntax_option_type(0))(3))`, with `g(int)` 1 and `g(unsigned)` 2. Verified as 1; binaries 2 2 2 2. libstdc++ gives that enumeration the type `unsigned int`, libc++ gives it none.
   - The same with `(E)0`, `static_cast`, `E(0) | 0` and `1 ? E(0) : 1` (`d_cast`, `d_static`, `d_or0`, `d_qm0`), and with `E{/**/}` or `(E{})` (`d_plusc`, `d_plusp`).
   - The braces are not the cause, since `E(0)` passes too. A library's enumerator is refused (`d_name`), and so is evaluated use of the type.
   - asm3 and p3base accept `d_plusc`. It looks like question 1617's kind, but C7 (i) says "no name of the library's".
   - The scan has the same gap: `braced_type` passes any enumeration, not only a verified file's.
2. **An alias named `final` or `override` passes the scan** behind `)`, `*`, `&` or `const`: `n * final{/**/}`.
   - No wrong program beyond question 1617. Computed aliases are refused where they are declared (`A/b/f1_*`).
   - `using final = std::ios_base::fmtflags;` is verified as 3 against 1, but `T(0)` over the same type is too (`A/c/lf_fmt_final.cpp`, `lc_fmt.cpp`).
3. **The advice "write `T(0)`" does not fit classes or variables** (last section).

## The coordinator's two points

I read `S/asm/src` as it was at about 15:16 and ran `frozen/asm5-try`, built 15:14. I did not check that the two are the same.
1. **An alias of its own name that ends in an instance or a library's class (asm4):** I have no wrong program. Four attempts (`A/d/w_onceown`, `w_oncepar`, `w_pair`, `w_pairg`) are refused by other rules, for the size or the type.
2. **The widened alias to a verified class:** I could not break it.
   - **Accepted, verified, and equal to the binaries:** a forward-declared class, two scopes with different classes, a using-declaration of the alias or the class, a chain, `const`, an unnamed class, the alias declared twice, a class of the same name in two namespaces that picks an overload.
   - **Refused:** an incomplete class, `tm` also when declared first in the program, a second alias of the name with a computed target, an alias of an enumeration.
   - **Class sizes the compilers could differ on** are refused at the class itself: bit-field, empty, union, `[[no_unique_address]]`, zero-length or flexible array, `aligned`, a library member, a block-scope class.

## What I attacked without a finding

- **C8, generated:** 10,500 layouts with `extern "C"`, inline, nested inline and unnamed namespaces, aliases, directives, function sets, zeros and braced lists.
  - 4,746 build with both compilers and 1,471 differ. asm4 refuses all 1,471; about 70 of them for another reason first.
  - Of 140 layouts where the compilers agree, asm4 accepts 8. All 8 verify with the binaries' value.
- **C8, directed:** default arguments (looked up where the function is declared), `extern "C"` in an unnamed namespace, a function typedef, block-scope declarations. All refused. `static` inside `extern "C"` and a function pointer variable are accepted, and the compilers agree there.
- **The scan:** local and block-scope aliases, `$` and UTF-8 names, a library alias's name that is also a variable or class, a variable or enumerator named like a library's class template, `-DBR={}`, default arguments, `T{{}}`, `T({})`, `T{0}`, compound literals.
- **Facts missing between encoder and driver:** exit 3, not a pass. By reading only.
- The diff adds no `inhale`, `assume` or `axiom`. The three checksums match.

## Notes

- **For the sessions that build these:** by reading, the class-head rule also passes `for (struct E e : Y{})`, a bit-field `enum E x : Y{} + 1` and `c ? new const struct S : T{}`. Today range-`for`, bit-fields and `new` are refused, and the last form did not compile. The scan needs another look when they come.
- User templates are refused, so template parameters gave me no road.

## Ordinary programs that asm3 accepts and asm4 refuses (by the hook)

- **`T(0)` works:** `id((std::uint32_t{}))`, `sizeof(std::size_t{})`, `(value_type{})` with `using value_type = int;` beside `<string>`.
- **`T(0)` is refused, "a struct built with parentheses (M7)":** `Pt{}` over a plain alias of a class, and `iterator{}` for the program's own `struct iterator` beside `<string>`.
  - `Pt p{}`, `iterator p = {}` and `iterator{0, 0}` are accepted.
  - asm5-try accepts plain aliases of a class. By reading it still refuses a class that shares a library alias's name.
- **The braces belong to a variable, so the message does not fit:** `int* pointer{};`, `const char* iterator{};`, `W{.pointer{}, .n{}}`, `int (*fp)(std::size_t){};`, `int a{}, size_type{};`. `= nullptr` is accepted for `pointer`, `.pointer` and `fp`. I did not try a way out for the last one.

## Not reached

- `run_tests.py`, the self-tests, the regeneration, the test drafts.
- `--stdlib=libstdc++`, pairs in a user header or from a system header's macro, pasted names, `using enum`, discarded branches.
- Z's own 33 programs: I did not rerun them.

## Conduct

- At most four verifier runs at a time, all through `memrun` with `MEM_ONE=16G`. Compilers and binaries ran outside it, up to eight jobs at once.
- No `cd` into a worktree; the runs' working folders were in my scratchpad and are removed. I wrote only under A (22 MB) and there. None of my processes is left.
